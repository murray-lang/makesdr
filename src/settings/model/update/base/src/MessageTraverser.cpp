#include <CrossPlatformTypes.h>
#include "settings/model/update/MessageTraverser.h"
#include "settings/model/update/FieldUpdateVariant.h"
// #include "settings/model/core/MessageTagLookup.h"

#include "pb_common.h"
#include <cmath>
#include <cstring>

ResultCode
MessageTraverser::updateField(pb_field_iter_t* iter, const FieldUpdateVariant &value)
{
   void* target_ptr = iter->pData;

  if (PB_ATYPE(iter->type) == PB_ATYPE_POINTER) {
    // For pointer types, dereference first
    target_ptr = *(void**)iter->pData;
    if (!target_ptr) {
      return ResultCode::ERR_SETTING_POINTER_FIELD_NULL;
    }
  }

  // Handle different field types
  pb_type_t ltype = PB_LTYPE(iter->type);
  switch (ltype) {
  case PB_LTYPE_BOOL: {
    const bool* pBoolValue = get_if<bool>(&value);
    if (pBoolValue == nullptr) {
      return ResultCode::ERR_SETTING_EXPECT_BOOL;
    }
    *static_cast<bool *>(target_ptr) = *pBoolValue;
    break;
  }
  case PB_LTYPE_VARINT:
  case PB_LTYPE_SVARINT:
    if (iter->data_size == sizeof(int32_t)) {
      const int32_t* pInt32Value = get_if<int32_t>(&value);
      if (pInt32Value == nullptr) {
        return ResultCode::ERR_SETTING_EXPECT_INT32;
      }
      *static_cast<int32_t *>(target_ptr) = *pInt32Value;
    } else if (iter->data_size == sizeof(int64_t)) {
      return visit(PromotingIntUpdateVisitor<int64_t, ResultCode::ERR_SETTING_EXPECT_INT64>{target_ptr}, value);
    }
    break;

  case PB_LTYPE_UVARINT:
    if (iter->data_size == sizeof(uint8_t)) {
      // enums with GCC on STM32 are given the type of the smallest type that will fit all of the values.
      // That means uint8_t in this context, so nanopb enums are detected here as bytes.
      // FieldUpdateVariant stores enum values such as Mode::Type as uint32_t, so make the conversion.
      const uint32_t* pUint32Value = get_if<uint32_t>(&value);
      if (pUint32Value == nullptr) {
        return ResultCode::ERR_SETTING_EXPECT_UINT32;
      }
      *static_cast<uint8_t *>(target_ptr) = static_cast<uint8_t>(*pUint32Value);
    } else if (iter->data_size == sizeof(uint32_t) || iter->data_size == sizeof(uint8_t)) {
      const uint32_t* pUint32Value = get_if<uint32_t>(&value);
      if (pUint32Value == nullptr) {
        return ResultCode::ERR_SETTING_EXPECT_UINT32;
      }
      *static_cast<uint32_t *>(target_ptr) = *pUint32Value;
    } else if (iter->data_size == sizeof(uint64_t)) {
      return visit(PromotingIntUpdateVisitor<uint64_t, ResultCode::ERR_SETTING_EXPECT_UINT64>{target_ptr}, value);
    }
    break;

  case PB_LTYPE_FIXED32: {
    const float* pFloatValue = get_if<float>(&value);
    if (pFloatValue == nullptr) {
      return ResultCode::ERR_SETTING_EXPECT_FLOAT;
    }
    *static_cast<float *>(target_ptr) = *pFloatValue;
    break;
  }
  case PB_LTYPE_FIXED64: {
      return ResultCode::ERR_SETTING_UNSUPPORTED_TYPE;
    // const double* pDoubleValue = get_if<double>(&value);
    // if (pDoubleValue == nullptr) {
    //   return ResultCode::ERR_SETTING_EXPECT_DOUBLE;
    // }
    // *static_cast<double *>(target_ptr) = *pDoubleValue;
    // break;
  }
  case PB_LTYPE_STRING: {
    const StringValue stringValue = getStringValue(value);

    if (stringValue.data == nullptr) {
      return ResultCode::ERR_SETTING_EXPECT_STRING;
    }
    if (stringValue.size > iter->data_size - 1) {
      return ResultCode::ERR_SETTING_STRING_TOO_LONG;
    }
    strncpy(static_cast<char *>(target_ptr), stringValue.data, stringValue.size);
    static_cast<char *>(target_ptr)[stringValue.size] = '\0';
    break;
  }
  default:
    return ResultCode::ERR_SETTING_UNSUPPORTED_TYPE;
  }
  // set has_<blah> or which_<blah>
  markFieldPresent(iter);
  return ResultCode::OK;
}

void
MessageTraverser::pb_calc_steppable_float(float oldValue, float delta, float coarseStep, float fineStep, bool useFine, float* newValue)
{
  float step = useFine ? fineStep : coarseStep;
  float value = oldValue + delta*step;
  // Snap to a multiple of the step size
  // if (step != 0.0f) {
  //   value = std::floor(value / step) * step;
  // }
  *newValue = value;
}

void
MessageTraverser::pb_calc_steppable_int64(int64_t oldValue, int64_t delta, int64_t coarseStep, int64_t fineStep, int64_t useFine, int64_t* newValue)
{
  int64_t step = useFine ? fineStep : coarseStep;
  int64_t value = oldValue + delta*step;
  // Snap to a multiple of the step size
  if (step != 0) {
    value -= value % step;
  }
  *newValue = value;
}

ResultCode
MessageTraverser::updateSteppable(pb_field_iter_t* msg_iter, const FieldUpdateVariant& steppableValue)
{
  void* steppable_msg = msg_iter->pData;
  const pb_msgdesc_t* steppable_desc = msg_iter->submsg_desc;
  pb_field_iter_t value_iter;
  pb_field_iter_t other_iter;

  if (!pb_field_iter_begin(&value_iter, steppable_desc, steppable_msg)) {
    return ResultCode::ERR_SETTING_EMPTY_MESSAGE;
  }
  // The value_iter stays unchanged so that the value can be updated.
  // Get another one to step through the other fields
  pb_field_iter_begin(&other_iter, steppable_desc, steppable_msg);

  // Find the value field
  if (!pb_field_iter_find(&value_iter, 1)) {
    return ResultCode::ERR_SETTING_FIELD_NOT_FOUND;
  }
  void* value = value_iter.pData;
  pb_type_t type = PB_LTYPE(value_iter.type);

  if (!pb_field_iter_find(&other_iter, 2)) { // "Coarse delta tag
    return ResultCode::ERR_SETTING_STEPPABLE_COARSE_NOT_FOUND;
  }
  void* coarse_delta = other_iter.pData;

  if (!pb_field_iter_find(&other_iter, 3)) {
    return ResultCode::ERR_SETTING_STEPPABLE_FINE_NOT_FOUND;
  }
  void* fine_delta = other_iter.pData;

  if (!pb_field_iter_find(&other_iter, 4)) {
    return ResultCode::ERR_SETTING_STEPPABLE_USE_FINE_NOT_FOUND;
  }
  void* use_fine = other_iter.pData;
  bool useFine = *(bool*)use_fine;

  if (type == PB_LTYPE_FIXED32) {
    float delta = 0.0f;
    if (holds_alternative<float>(steppableValue)) {
      delta = get<float>(steppableValue);
    } else if (holds_alternative<int32_t>(steppableValue)) {
      delta = static_cast<float>(get<int32_t>(steppableValue));
    } else {
      return ResultCode::ERR_SETTING_EXPECT_FLOAT;
    }
    float result;
    pb_calc_steppable_float(*(float*)value, delta, *(float*)coarse_delta, *(float*)fine_delta, useFine, &result);

    return updateField(&value_iter, result);
  }
  if (type == PB_LTYPE_VARINT) {
    int64_t delta;
    ResultCode rc = visit(PromotingIntUpdateVisitor<int64_t, ResultCode::ERR_SETTING_EXPECT_INT64>{&delta}, steppableValue);
    if (rc != ResultCode::OK) {
      return rc;
    }
    int64_t result;
    pb_calc_steppable_int64(*(int64_t*)value, delta, *(int64_t*)coarse_delta, *(int64_t*)fine_delta, useFine, &result);

    return updateField(&value_iter, result);
  }
  return ResultCode::ERR_SETTING_STEPPABLE_TYPE_UNSUPPORTED;
}

ResultCode
MessageTraverser::updateField(
  void* pMessage,
  const pb_msgdesc_t *pDescriptor,
  const FieldPath &path,
  const FieldUpdateVariant &value,
  uint32_t startingAtIndex
)
{
  pb_field_iter_t iter;
  void* current_message = pMessage;
  const pb_msgdesc_t* current_desc = pDescriptor;

  uint32_t pathLength = path.size();
  if (pathLength == 0) {
    return ResultCode::ERR_SETTING_PATH_LENGTH_ZERO;
  }
  if (pathLength > MAX_FIELD_PATH_LENGTH) {
    return ResultCode::ERR_SETTING_PATH_TOO_LONG;
  }
  // Parents' has_<> flags, set once the update succeeds. Only the pSize pointers
  // are kept (not whole iterators) to keep this frame small on small task stacks.
  void* ancestor_presence[MAX_FIELD_PATH_LENGTH];
  size_t parent_count = 0;

  // For ordinary values, traverse through all but the last field ID.
  // If the value is a Steppable message then include that in the traversal
  bool leafIsSteppable = path.back() > 1000;
  size_t messageCount = leafIsSteppable ? pathLength : pathLength - 1;
  for (size_t i = startingAtIndex; i < messageCount; i++) {
    if (!pb_field_iter_begin(&iter, current_desc, current_message)) {
      return ResultCode::ERR_SETTING_EMPTY_MESSAGE;
    }
    uint32_t tag = path.at(i);
    // Find the field with the specified tag
    if (!pb_field_iter_find(&iter, tag)) {
      return ResultCode::ERR_SETTING_FIELD_NOT_FOUND;
    }

    // Verify this is a submessage type
    if (!PB_LTYPE_IS_SUBMSG(iter.type)) {
      return ResultCode::ERR_SETTING_PATH_TOO_LONG;
    }

    // Remember this parent's presence flag for a later update
    ancestor_presence[parent_count++] = iter.pSize;

    // Get pointer to the submessage
    if (PB_ATYPE(iter.type) == PB_ATYPE_POINTER) {
      // For pointer type, dereference to get the submessage
      void** ptr = (void**)iter.pData;
      if (!*ptr) {
        return ResultCode::ERR_SETTING_POINTER_FIELD_NULL;
      }
      current_message = *ptr;
    }
    else {
      // For static type, pData points directly to the submessage
      current_message = iter.pData;
    }

    // Tags over 1000 identify steppable fields...but the path leaf might be one of the fields within the steppable!
    if (tag > 1000 && leafIsSteppable) {
      ResultCode rc = updateSteppable(&iter, value);
      if (rc == ResultCode::OK) {
        for (size_t i = 0; i < parent_count; i++) {
          if (ancestor_presence[i]) {
            *static_cast<bool *>(ancestor_presence[i]) = true;
          }
        }
      }
      return rc;
    }

    current_desc = iter.submsg_desc;
    if (!current_desc) {
      return ResultCode::ERR_SETTING_PATH_TOO_LONG;
    }
  }

  // Now handle the final field (the one to update)
  if (!pb_field_iter_begin(&iter, current_desc, current_message)) {
    return ResultCode::ERR_SETTING_EMPTY_MESSAGE;
  }

  if (!pb_field_iter_find(&iter, path[pathLength - 1])) {
    return ResultCode::ERR_SETTING_UNKNOWN_TAG;
  }

  ResultCode result = updateField(&iter, value);
  // If the update was successful then mark all ancestors as changed
  if (result == ResultCode::OK) {
    for (size_t i = 0; i < parent_count; i++) {
      if (ancestor_presence[i]) {
        *static_cast<bool *>(ancestor_presence[i]) = true;
      }
    }
  }

  return result;
}

ResultCode
MessageTraverser::markFieldPresent(const pb_field_iter_t* iter)
{
  if (iter == nullptr || iter->pSize == nullptr) {
    return ResultCode::ERR_SETTING_EXPECT_OPTIONAL_OR_ONEOF;
  }

  if (PB_HTYPE(iter->type) == PB_HTYPE_ONEOF) {
    *static_cast<pb_size_t*>(iter->pSize) = iter->tag;
  } else {
    *static_cast<bool*>(iter->pSize) = true;
  }
  return ResultCode::OK;
}

ResultCode
MessageTraverser::mergePresentFields(const void* pRhsMessage)
{
  if (m_pMessage == nullptr || pRhsMessage == nullptr || m_pDescriptor == nullptr) {
    return ResultCode::ERR_SETTING_POINTER_FIELD_NULL;
  }

  return mergePresentFields(m_pMessage, pRhsMessage, m_pDescriptor);
}

bool
MessageTraverser::fieldHasMergeablePresence(const pb_field_iter_t* iter)
{
  if (iter == nullptr) {
    return false;
  }

  const pb_type_t htype = PB_HTYPE(iter->type);

  if (htype == PB_HTYPE_OPTIONAL) {
    return iter->pSize != nullptr && *static_cast<const bool*>(iter->pSize);
  }

  if (htype == PB_HTYPE_REPEATED) {
    return iter->pSize != nullptr && *static_cast<const pb_size_t*>(iter->pSize) > 0;
  }

  if (htype == PB_HTYPE_ONEOF) {
    if (iter->pSize == nullptr) {
      return false;
    }

    const pb_size_t which = *static_cast<const pb_size_t*>(iter->pSize);

    /*
     * Patch semantics:
     *   which_* == 0       -> rhs did not update this oneof
     *   which_* == tag     -> rhs selected this oneof member
     *   which_* != tag     -> another oneof member is selected; ignore this member
     */
    return which != 0 && which == iter->tag;
  }

  return false;
}

bool
MessageTraverser::shouldVisitField(const pb_field_iter_t* iter)
{
  if (iter == nullptr) {
    return false;
  }

  if (fieldHasMergeablePresence(iter)) {
    return true;
  }

  /*
   * Singular submessages do not have has_* presence, but they may contain
   * optional/oneof fields deeper in the tree. Visit them as structural
   * containers. Singular scalar fields are skipped because there is no
   * reliable presence signal in a zero-init patch message.
   */
  return PB_LTYPE_IS_SUBMSG(iter->type) &&
         PB_HTYPE(iter->type) != PB_HTYPE_OPTIONAL &&
         PB_HTYPE(iter->type) != PB_HTYPE_REPEATED &&
         PB_HTYPE(iter->type) != PB_HTYPE_ONEOF;
}

ResultCode
MessageTraverser::copyPresentField(pb_field_iter_t* pLhsIter, const pb_field_iter_t* pRhsIter)
{
  if (pLhsIter == nullptr || pRhsIter == nullptr) {
    return ResultCode::ERR_SETTING_POINTER_FIELD_NULL;
  }

  if (PB_ATYPE(pLhsIter->type) == PB_ATYPE_POINTER ||
      PB_ATYPE(pRhsIter->type) == PB_ATYPE_POINTER) {
    return ResultCode::ERR_SETTING_UNSUPPORTED_TYPE;
  }

  if (PB_ATYPE(pLhsIter->type) == PB_ATYPE_CALLBACK ||
      PB_ATYPE(pRhsIter->type) == PB_ATYPE_CALLBACK) {
    return ResultCode::ERR_SETTING_UNSUPPORTED_TYPE;
  }

  const pb_type_t htype = PB_HTYPE(pRhsIter->type);

  if (htype == PB_HTYPE_ONEOF) {
    if (pLhsIter->pSize == nullptr || pRhsIter->pSize == nullptr) {
      return ResultCode::ERR_SETTING_EXPECT_OPTIONAL_OR_ONEOF;
    }

    const pb_size_t rhsWhich = *static_cast<const pb_size_t*>(pRhsIter->pSize);

    if (rhsWhich == 0 || rhsWhich != pRhsIter->tag) {
      return ResultCode::OK;
    }

    std::memcpy(pLhsIter->pData, pRhsIter->pData, pRhsIter->data_size);
    *static_cast<pb_size_t*>(pLhsIter->pSize) = rhsWhich;
    return ResultCode::OK;
  }

  if (htype == PB_HTYPE_REPEATED) {
    if (pLhsIter->pSize == nullptr || pRhsIter->pSize == nullptr) {
      return ResultCode::ERR_SETTING_EXPECT_OPTIONAL_OR_ONEOF;
    }

    const pb_size_t rhsCount = *static_cast<const pb_size_t*>(pRhsIter->pSize);

    if (rhsCount == 0) {
      return ResultCode::OK;
    }

    std::memcpy(pLhsIter->pData, pRhsIter->pData, pRhsIter->data_size * rhsCount);
    *static_cast<pb_size_t*>(pLhsIter->pSize) = rhsCount;
    return ResultCode::OK;
  }

  std::memcpy(pLhsIter->pData, pRhsIter->pData, pRhsIter->data_size);

  if (htype == PB_HTYPE_OPTIONAL) {
    return markFieldPresent(pLhsIter);
  }

  return ResultCode::OK;
}

ResultCode
MessageTraverser::mergePresentFields(
  void* pLhsMessage,
  const void* pRhsMessage,
  const pb_msgdesc_t* pDescriptor
)
{
  if (pLhsMessage == nullptr || pRhsMessage == nullptr || pDescriptor == nullptr) {
    return ResultCode::ERR_SETTING_POINTER_FIELD_NULL;
  }

  pb_field_iter_t lhsIter;
  pb_field_iter_t rhsIter;

  const bool lhsHasField = pb_field_iter_begin(&lhsIter, pDescriptor, pLhsMessage);
  const bool rhsHasField = pb_field_iter_begin(&rhsIter, pDescriptor, const_cast<void*>(pRhsMessage));

  if (!lhsHasField || !rhsHasField) {
    return lhsHasField == rhsHasField ? ResultCode::OK : ResultCode::ERR_SETTING_FIELD_NOT_FOUND;
  }

  bool lhsValid = true;
  bool rhsValid = true;

  while (lhsValid && rhsValid) {
    if (lhsIter.tag != rhsIter.tag) {
      return ResultCode::ERR_SETTING_FIELD_NOT_FOUND;
    }

    if (shouldVisitField(&rhsIter)) {
      if (PB_ATYPE(lhsIter.type) == PB_ATYPE_POINTER ||
          PB_ATYPE(rhsIter.type) == PB_ATYPE_POINTER) {
        return ResultCode::ERR_SETTING_UNSUPPORTED_TYPE;
      }

      if (PB_ATYPE(lhsIter.type) == PB_ATYPE_CALLBACK ||
          PB_ATYPE(rhsIter.type) == PB_ATYPE_CALLBACK) {
        return ResultCode::ERR_SETTING_UNSUPPORTED_TYPE;
      }

      if (PB_LTYPE_IS_SUBMSG(rhsIter.type)) {
        if (rhsIter.submsg_desc == nullptr) {
          return ResultCode::ERR_SETTING_PATH_TOO_LONG;
        }

        const pb_type_t rhsHtype = PB_HTYPE(rhsIter.type);

        if (rhsHtype == PB_HTYPE_ONEOF) {
          if (lhsIter.pSize == nullptr || rhsIter.pSize == nullptr) {
            return ResultCode::ERR_SETTING_EXPECT_OPTIONAL_OR_ONEOF;
          }

          const pb_size_t rhsWhich = *static_cast<const pb_size_t*>(rhsIter.pSize);

          /*
           * rhs.which_* == 0 means "ignore this oneof".
           * Normally this cannot be reached because shouldVisitField() filters
           * it out, but keep the guard here to preserve patch semantics.
           */
          if (rhsWhich == 0 || rhsWhich != rhsIter.tag) {
            lhsValid = pb_field_iter_next(&lhsIter);
            rhsValid = pb_field_iter_next(&rhsIter);
            continue;
          }

          const pb_size_t lhsWhich = *static_cast<const pb_size_t*>(lhsIter.pSize);

          /*
           * rhs selected a oneof member. That selected member has precedence.
           * If lhs had a different active member, clear this member's storage
           * before merging into it.
           */
          if (lhsWhich != rhsWhich) {
            std::memset(lhsIter.pData, 0, lhsIter.data_size);
          }

          *static_cast<pb_size_t*>(lhsIter.pSize) = rhsWhich;
        }

        ResultCode rc = mergePresentFields(lhsIter.pData, rhsIter.pData, rhsIter.submsg_desc);
        if (rc != ResultCode::OK) {
          return rc;
        }

        if (PB_HTYPE(lhsIter.type) == PB_HTYPE_OPTIONAL) {
          rc = markFieldPresent(&lhsIter);
          if (rc != ResultCode::OK) {
            return rc;
          }
        }
      } else {
        ResultCode rc = copyPresentField(&lhsIter, &rhsIter);
        if (rc != ResultCode::OK) {
          return rc;
        }
      }
    }

    lhsValid = pb_field_iter_next(&lhsIter);
    rhsValid = pb_field_iter_next(&rhsIter);
  }

  return lhsValid == rhsValid ? ResultCode::OK : ResultCode::ERR_SETTING_FIELD_NOT_FOUND;
}

ResultCode
MessageTraverser::getField(pb_field_iter_t* iter, FieldUpdateVariant& value)
{
  void* source_ptr = iter->pData;

  if (PB_ATYPE(iter->type) == PB_ATYPE_POINTER) {
    // For pointer types, dereference first
    source_ptr = *(void**)iter->pData;
    if (!source_ptr) {
      return ResultCode::ERR_SETTING_POINTER_FIELD_NULL;
    }
  }

  // Handle different field types
  pb_type_t ltype = PB_LTYPE(iter->type);
  switch (ltype) {
  case PB_LTYPE_BOOL:
    value = *static_cast<bool*>(source_ptr);
    break;

  case PB_LTYPE_VARINT:
  case PB_LTYPE_SVARINT:
    if (iter->data_size == sizeof(int32_t)) {
      value = *static_cast<int32_t*>(source_ptr);
    } else if (iter->data_size == sizeof(int64_t)) {
      value = *static_cast<int64_t*>(source_ptr);
    }
    break;

  case PB_LTYPE_UVARINT:
    if (iter->data_size == sizeof(uint32_t)) {
      value = *static_cast<uint32_t*>(source_ptr);
    } else if (iter->data_size == sizeof(uint64_t)) {
      value = *static_cast<int64_t*>(source_ptr); // Note: converting to signed (limited number of types in variant)
    }
    break;

  case PB_LTYPE_FIXED32:
    value = *static_cast<float*>(source_ptr);
    break;

  // case PB_LTYPE_FIXED64:
  //   value = *static_cast<double*>(source_ptr);
  //   break;

  case PB_LTYPE_STRING: {
    const char* str = static_cast<const char*>(source_ptr);
    // Use NameString as the default string type for retrieval
    value = NameString(str);
    break;
  }

  default:
    return ResultCode::ERR_SETTING_UNSUPPORTED_TYPE;
  }

  return ResultCode::OK;
}



ResultCode
MessageTraverser::getField(
  void* pMessage,
  const pb_msgdesc_t *pDescriptor,
  const FieldPath &path,
  FieldUpdateVariant &value
  )
{
  bool retrieved;
  return getField(pMessage, pDescriptor, path, value, false, false, retrieved);
}

ResultCode
MessageTraverser::getField(
  void* pMessage,
  const pb_msgdesc_t *pDescriptor,
  const FieldPath &path,
  FieldUpdateVariant &value,
  bool mustHave,
  bool parentsMustHave,
  bool& retrieved
)
{
  pb_field_iter_t iter;
  void* current_message = pMessage;
  const pb_msgdesc_t* current_desc = pDescriptor;

  uint32_t pathLength = path.size();
  retrieved = false;

  // Traverse through all but the last field ID
  for (size_t i = 0; i < pathLength - 1; i++) {
    if (!pb_field_iter_begin(&iter, current_desc, current_message)) {
      return ResultCode::ERR_SETTING_EMPTY_MESSAGE;
    }

    uint32_t tag = path.at(i);

    // Find the field with the specified tag
    if (!pb_field_iter_find(&iter, tag)) {
      return ResultCode::ERR_SETTING_FIELD_NOT_FOUND;
    }

    // Verify this is a submessage type
    if (!PB_LTYPE_IS_SUBMSG(iter.type)) {
      return ResultCode::ERR_SETTING_PATH_TOO_LONG;
    }

    // Check parent presence if required
    if (parentsMustHave) {
      if (PB_HTYPE(iter.type) == PB_HTYPE_OPTIONAL) {
        if (iter.pSize == nullptr || !*static_cast<const bool*>(iter.pSize)) {
          // Parent is not present - return OK but with retrieved=false
          return ResultCode::OK;
        }
      } else if (PB_HTYPE(iter.type) == PB_HTYPE_ONEOF) {
        if (iter.pSize == nullptr) {
          return ResultCode::ERR_SETTING_EXPECT_OPTIONAL_OR_ONEOF;
        }
        const pb_size_t which = *static_cast<const pb_size_t*>(iter.pSize);
        if (which != iter.tag) {
          // This oneof member is not selected - return OK but with retrieved=false
          return ResultCode::OK;
        }
      }
    }

    // Get pointer to the submessage
    if (PB_ATYPE(iter.type) == PB_ATYPE_POINTER) {
      // For pointer type, dereference to get the submessage
      void** ptr = (void**)iter.pData;
      if (!*ptr) {
        return ResultCode::ERR_SETTING_POINTER_FIELD_NULL;
      }
      current_message = *ptr;
    }
    else {
      // For static type, pData points directly to the submessage
      current_message = iter.pData;
    }

    current_desc = iter.submsg_desc;
    if (!current_desc) {
      return ResultCode::ERR_SETTING_PATH_TOO_LONG;
    }
  }

  // Now handle the final field (the one to retrieve)
  if (!pb_field_iter_begin(&iter, current_desc, current_message)) {
    return ResultCode::ERR_SETTING_EMPTY_MESSAGE;
  }

  if (!pb_field_iter_find(&iter, path[pathLength - 1])) {
    return ResultCode::ERR_SETTING_UNKNOWN_TAG;
  }

  // Check leaf presence if required
  if (mustHave) {
    if (PB_HTYPE(iter.type) == PB_HTYPE_OPTIONAL) {
      if (iter.pSize == nullptr || !*static_cast<const bool*>(iter.pSize)) {
        // Field is not present - return OK but with retrieved=false
        return ResultCode::OK;
      }
    } else if (PB_HTYPE(iter.type) == PB_HTYPE_ONEOF) {
      if (iter.pSize == nullptr) {
        return ResultCode::ERR_SETTING_EXPECT_OPTIONAL_OR_ONEOF;
      }
      const pb_size_t which = *static_cast<const pb_size_t*>(iter.pSize);
      if (which != iter.tag) {
        // This oneof member is not selected - return OK but with retrieved=false
        return ResultCode::OK;
      }
    }
  }

  ResultCode rc = getField(&iter, value);
  if (rc == ResultCode::OK) {
    retrieved = true;
  }
  return rc;
}

ResultCode
MessageTraverser::setFieldPresence(
  void* pMessage,
  const pb_msgdesc_t *pDescriptor,
  const FieldPath &path,
  bool present)
{
  pb_field_iter_t iter;
  void* current_message = pMessage;
  const pb_msgdesc_t* current_desc = pDescriptor;

  uint32_t pathLength = path.size();

  if (pathLength == 0) {
    return ResultCode::ERR_SETTING_PATH_LENGTH_ZERO;
  }

  if (pathLength > MAX_FIELD_PATH_LENGTH) {
    return ResultCode::ERR_SETTING_PATH_TOO_LONG;
  }

  // Ancestors' has_<> flags (pSize pointers only, to keep the frame small)
  void* ancestor_presence[MAX_FIELD_PATH_LENGTH];
  size_t ancestor_count = 0;

  // Traverse through all but the last field ID
  for (size_t i = 0; i < pathLength - 1; i++) {
    if (!pb_field_iter_begin(&iter, current_desc, current_message)) {
      return ResultCode::ERR_SETTING_EMPTY_MESSAGE;
    }

    uint32_t tag = path.at(i);

    // Find the field with the specified tag
    if (!pb_field_iter_find(&iter, tag)) {
      return ResultCode::ERR_SETTING_FIELD_NOT_FOUND;
    }

    // Verify this is a submessage type
    if (!PB_LTYPE_IS_SUBMSG(iter.type)) {
      return ResultCode::ERR_SETTING_PATH_TOO_LONG;
    }

    // Remember this ancestor's presence flag
    ancestor_presence[ancestor_count++] = iter.pSize;

    // Get pointer to the submessage
    if (PB_ATYPE(iter.type) == PB_ATYPE_POINTER) {
      // For pointer type, dereference to get the submessage
      void** ptr = (void**)iter.pData;
      if (!*ptr) {
        return ResultCode::ERR_SETTING_POINTER_FIELD_NULL;
      }
      current_message = *ptr;
    }
    else {
      // For static type, pData points directly to the submessage
      current_message = iter.pData;
    }

    current_desc = iter.submsg_desc;
    if (!current_desc) {
      return ResultCode::ERR_SETTING_PATH_TOO_LONG;
    }
  }

  // Now handle the final field (the leaf)
  if (!pb_field_iter_begin(&iter, current_desc, current_message)) {
    return ResultCode::ERR_SETTING_EMPTY_MESSAGE;
  }

  if (!pb_field_iter_find(&iter, path[pathLength - 1])) {
    return ResultCode::ERR_SETTING_UNKNOWN_TAG;
  }

  if (present) {
    // Set has_<> to true for all ancestors
    for (size_t i = 0; i < ancestor_count; i++) {
      if (ancestor_presence[i]) {
        *static_cast<bool *>(ancestor_presence[i]) = true;
      }
    }
    // Set has_<> to true for the leaf
    return markFieldPresent(&iter);
  } else {
    // Only set has_<> to false for the leaf
    if (iter.pSize == nullptr) {
      return ResultCode::ERR_SETTING_EXPECT_OPTIONAL_OR_ONEOF;
    }

    if (PB_HTYPE(iter.type) == PB_HTYPE_ONEOF) {
      *static_cast<pb_size_t*>(iter.pSize) = 0;
    } else {
      *static_cast<bool*>(iter.pSize) = false;
    }
    return ResultCode::OK;
  }
}

ResultCode
MessageTraverser::setAllFieldsPresence(
  void* pMessage,
  const pb_msgdesc_t *pDescriptor,
  bool present,
  bool ignoreFirst)
{
  if (pMessage == nullptr || pDescriptor == nullptr) {
    return ResultCode::ERR_SETTING_POINTER_FIELD_NULL;
  }

  pb_field_iter_t iter;
  if (!pb_field_iter_begin(&iter, pDescriptor, pMessage)) {
    return ResultCode::OK; // Empty message is OK
  }

  if (ignoreFirst) {
    pb_field_iter_next(&iter);
  }

  do {
    // Set presence for this field if it has presence tracking
    if (iter.pSize != nullptr) {
      pb_type_t htype = PB_HTYPE(iter.type);

      if (htype == PB_HTYPE_OPTIONAL) {
        *static_cast<bool*>(iter.pSize) = present;
      }
      // else if (htype == PB_HTYPE_ONEOF) {
      //   if (present) {
      //     *static_cast<pb_size_t*>(iter.pSize) = iter.tag;
      //   } else {
      //     *static_cast<pb_size_t*>(iter.pSize) = 0;
      //   }
      // }
    }

    // Recursively process submessages
    if (PB_LTYPE_IS_SUBMSG(iter.type)) {
      void* submsg_ptr = iter.pData;

      if (PB_ATYPE(iter.type) == PB_ATYPE_POINTER) {
        submsg_ptr = *(void**)iter.pData;
        if (!submsg_ptr) {
          continue; // Skip null pointers
        }
      }

      if (iter.submsg_desc != nullptr) {
        ResultCode rc = setAllFieldsPresence(submsg_ptr, iter.submsg_desc, present);
        if (rc != ResultCode::OK) {
          return rc;
        }
      }
    }
  } while (pb_field_iter_next(&iter));

  return ResultCode::OK;
}

#ifdef USE_ETL
MessageTraverser::StringValue
MessageTraverser::StringValueVisitor::operator()(const NameString& value) const
{
  return {value.c_str(), static_cast<pb_size_t>(value.size())};
}

MessageTraverser::StringValue
MessageTraverser::StringValueVisitor::operator()(const LabelString& value) const
{
  return {value.c_str(), static_cast<pb_size_t>(value.size())};
}
#else
MessageTraverser::StringValue
MessageTraverser::StringValueVisitor::operator()(const std::string& value) const
{
  return {value.c_str(), static_cast<pb_size_t>(value.size())};
}
#endif

MessageTraverser::StringValue
MessageTraverser::getStringValue(const FieldUpdateVariant& value)
{
  return visit(StringValueVisitor{}, value);
}



