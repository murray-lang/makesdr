#pragma once

#include "ConfigBase.h"


namespace Config::Ui
{
  static constexpr auto type = "ui";

  using FaceString = String<24>;

  struct Fields
  {
    FaceString face;
  };
}

// using UiConfig = Config::Ui::Fields;
