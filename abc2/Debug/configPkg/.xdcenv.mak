#
_XDCBUILDCOUNT = 
ifneq (,$(findstring path,$(_USEXDCENV_)))
override XDCPATH = C:/ti/processor_sdk_rtos_am57xx_11_01_00_00/openmp_dsp_am57xx_2_06_03_00/packages;C:/ti/processor_sdk_rtos_am57xx_11_01_00_00/pdk_am57xx_1_0_21/packages;C:/ti/processor_sdk_rtos_am57xx_11_01_00_00/xdctools_3_55_02_22_core/packages;C:/ti/processor_sdk_rtos_am57xx_11_01_00_00/edma3_lld_2_12_05_30E/packages;C:/ti/processor_sdk_rtos_am57xx_11_01_00_00/framework_components_3_40_02_07/packages;C:/ti/processor_sdk_rtos_am57xx_11_01_00_00/framework_components_3_40_02_07/examples;C:/ti/processor_sdk_rtos_am57xx_11_01_00_00/imglib_c66x_3_1_1_0/packages;C:/ti/processor_sdk_rtos_am57xx_11_01_00_00/ipc_3_52_00_00/packages;C:/ti/processor_sdk_rtos_am57xx_11_01_00_00/ndk_3_61_01_01/packages;C:/ti/processor_sdk_rtos_am57xx_11_01_00_00/bios_6_76_03_01/packages;C:/ti/processor_sdk_rtos_am57xx_11_01_00_00/uia_2_30_01_02/packages;C:/ti/processor_sdk_rtos_am57xx_11_01_00_00/xdais_7_24_00_04/packages;C:/ti/processor_sdk_rtos_am57xx_11_01_00_00/xdais_7_24_00_04/examples
override XDCROOT = C:/ti/processor_sdk_rtos_am57xx_11_01_00_00/xdctools_3_55_02_22_core
override XDCBUILDCFG = ./config.bld
endif
ifneq (,$(findstring args,$(_USEXDCENV_)))
override XDCARGS = 
override XDCTARGETS = 
endif
#
ifeq (0,1)
PKGPATH = C:/ti/processor_sdk_rtos_am57xx_11_01_00_00/openmp_dsp_am57xx_2_06_03_00/packages;C:/ti/processor_sdk_rtos_am57xx_11_01_00_00/pdk_am57xx_1_0_21/packages;C:/ti/processor_sdk_rtos_am57xx_11_01_00_00/xdctools_3_55_02_22_core/packages;C:/ti/processor_sdk_rtos_am57xx_11_01_00_00/edma3_lld_2_12_05_30E/packages;C:/ti/processor_sdk_rtos_am57xx_11_01_00_00/framework_components_3_40_02_07/packages;C:/ti/processor_sdk_rtos_am57xx_11_01_00_00/framework_components_3_40_02_07/examples;C:/ti/processor_sdk_rtos_am57xx_11_01_00_00/imglib_c66x_3_1_1_0/packages;C:/ti/processor_sdk_rtos_am57xx_11_01_00_00/ipc_3_52_00_00/packages;C:/ti/processor_sdk_rtos_am57xx_11_01_00_00/ndk_3_61_01_01/packages;C:/ti/processor_sdk_rtos_am57xx_11_01_00_00/bios_6_76_03_01/packages;C:/ti/processor_sdk_rtos_am57xx_11_01_00_00/uia_2_30_01_02/packages;C:/ti/processor_sdk_rtos_am57xx_11_01_00_00/xdais_7_24_00_04/packages;C:/ti/processor_sdk_rtos_am57xx_11_01_00_00/xdais_7_24_00_04/examples;C:/ti/processor_sdk_rtos_am57xx_11_01_00_00/xdctools_3_55_02_22_core/packages;..
HOSTOS = Windows
endif
