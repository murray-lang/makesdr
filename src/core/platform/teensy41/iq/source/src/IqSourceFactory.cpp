#include "iq/source/IqSourceFactory.h"

ResultCode
IqSourceFactory::create(const Config::IqIo::IqSourceConfigVariant& config, IqSourceVariant& source)
{
  if (holds_alternative<Config::AudioSignalIqSource::Fields>(config)) {
    source.emplace<UsbAudioIqSource>();
    const ResultCode rc = get<UsbAudioIqSource>(source).configure(get<Config::AudioSignalIqSource::Fields>(config));
    if (rc != ResultCode::OK) {
      source.emplace<monostate>();
    }
    return rc;
  }
  if (holds_alternative<Config::AdcIqSource::Fields>(config)) {
    source.emplace<ShieldIqSource>();
    const ResultCode rc = get<ShieldIqSource>(source).configure(get<Config::AdcIqSource::Fields>(config));
    if (rc != ResultCode::OK) {
      source.emplace<monostate>();
    }
    return rc;
  }
  return ResultCode::ERR_IQ_SOURCE_UNKNOWN_TYPE;
}
