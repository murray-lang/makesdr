#include "settings/model/meta/band/shortwaveBandCategories.h"

makesdr_BandCategoryListPb shortwaveBandCategories = {
  .categories_count = 3,
  .categories = {
    {
      "mw", "MW", true, {
        1,
        {
          {"MW", "MW", 526500, 160650, 810000, 1000, 9000, makesdr_ModeType_MODE_AMW}
        }
      }
    },
    {
      "hf", "HF", true, {
        9,
        {
          {"160m", "160m", 1800000, 1875000, 1840000, 100, 1000, makesdr_ModeType_MODE_LSB},
          {"80m", "80m", 3500000, 3800000, 3600000, 100, 1000, makesdr_ModeType_MODE_LSB},
          {"40m", "40m", 7000000, 7300000, 7100000, 100, 1000, makesdr_ModeType_MODE_LSB},
          {"30m", "30m", 10100000, 10150000, 10125000, 100, 1000, makesdr_ModeType_MODE_USB},
          {"20m", "20m", 14000000, 14350000, 14200000, 100, 1000, makesdr_ModeType_MODE_USB},
          {"17m", "17m", 18068000, 18168000, 18100000, 100, 1000, makesdr_ModeType_MODE_USB},
          {"15m", "15m", 21000000, 21450000, 21200000, 100, 1000, makesdr_ModeType_MODE_USB},
          {"12m", "12m", 24890000, 24990000, 24930000, 100, 1000, makesdr_ModeType_MODE_USB},
          {"10m", "10m", 28000000, 29700000, 28400000, 100, 1000, makesdr_ModeType_MODE_USB}
        }
      }
    },
    {
      "sw", "SW", true, {
        13,
        {
          {"120m", "120m", 2300000, 2495000, 2400000, 1000, 5000, makesdr_ModeType_MODE_AMW},
          {"90m", "90m", 3200000, 3400000, 3300000, 1000, 5000, makesdr_ModeType_MODE_AMW},
          {"75m", "75m", 3900000, 4000000, 3950000, 1000, 5000, makesdr_ModeType_MODE_AMW},
          {"60m", "60m", 4750000, 5060000, 4900000, 1000, 5000, makesdr_ModeType_MODE_AMW},
          {"49m", "49m", 5900000, 6200000, 6100000, 1000, 5000, makesdr_ModeType_MODE_AMW},
          {"41m", "41m", 7200000, 7600000, 7400000, 1000, 5000, makesdr_ModeType_MODE_AMW},
          {"31m", "31m", 9400000, 9900000, 9600000, 1000, 5000, makesdr_ModeType_MODE_AMW},
          {"25m", "25m", 11600000, 12200000, 11900000, 1000, 5000, makesdr_ModeType_MODE_AMW},
          {"22m", "22m", 13570000, 13870000, 13700000, 1000, 5000, makesdr_ModeType_MODE_AMW},
          {"19m", "19m", 15100000, 15800000, 15400000, 1000, 5000, makesdr_ModeType_MODE_AMW},
          {"16m", "16m", 17480000, 17900000, 17700000, 1000, 5000, makesdr_ModeType_MODE_AMW},
          {"13m", "13m", 21450000, 21850000, 21650000, 1000, 5000, makesdr_ModeType_MODE_AMW},
          {"11m", "11m", 25600000, 26100000, 25850000, 1000, 5000, makesdr_ModeType_MODE_AMW}
        }
      }
    }
  }
};