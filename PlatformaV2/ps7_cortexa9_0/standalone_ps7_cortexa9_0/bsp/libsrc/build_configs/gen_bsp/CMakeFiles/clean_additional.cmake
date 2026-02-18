# Additional clean files
cmake_minimum_required(VERSION 3.16)

if("${CONFIG}" STREQUAL "" OR "${CONFIG}" STREQUAL "")
  file(REMOVE_RECURSE
  "D:\\FACULTATE\\ANUL3\\SEMESTRU1\\SSC\\PROIECT\\PlatformaV2\\ps7_cortexa9_0\\standalone_ps7_cortexa9_0\\bsp\\include\\sleep.h"
  "D:\\FACULTATE\\ANUL3\\SEMESTRU1\\SSC\\PROIECT\\PlatformaV2\\ps7_cortexa9_0\\standalone_ps7_cortexa9_0\\bsp\\include\\xiltimer.h"
  "D:\\FACULTATE\\ANUL3\\SEMESTRU1\\SSC\\PROIECT\\PlatformaV2\\ps7_cortexa9_0\\standalone_ps7_cortexa9_0\\bsp\\include\\xtimer_config.h"
  "D:\\FACULTATE\\ANUL3\\SEMESTRU1\\SSC\\PROIECT\\PlatformaV2\\ps7_cortexa9_0\\standalone_ps7_cortexa9_0\\bsp\\lib\\libxiltimer.a"
  )
endif()
