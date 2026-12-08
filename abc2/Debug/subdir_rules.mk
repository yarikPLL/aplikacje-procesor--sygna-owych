################################################################################
# Automatically-generated file. Do not edit!
################################################################################

SHELL = cmd.exe

# Each subdirectory must supply rules for building sources it contributes
%.obj: ../%.c $(GEN_OPTS) | $(GEN_FILES) $(GEN_MISC_FILES)
	@echo 'C6000 Compiler - building file: "$<"'
	"C:/ti/ti-cgt-c6000_8.3.15/bin/cl6x" -mv6600 --include_path="D:/257786ccs21/abc2" --include_path="C:/ti/ti-cgt-c6000_8.3.15/include" --define=am5728 --define=SOC_AM572x --define=core1 -g --diag_warning=225 --diag_wrap=off --display_error_number --preproc_with_compile --preproc_dependency="$(basename $(<F)).d_raw" $(GEN_OPTS__FLAG) "$<"
	@echo 'Finished building: "$<"'
	@echo ' '

build-1204313621:
	@$(MAKE) --no-print-directory -Onone -f subdir_rules.mk build-1204313621-inproc

build-1204313621-inproc: ../abc.cfg
	@echo 'XDCtools - building file: "$<"'
	"C:/ti/processor_sdk_rtos_am57xx_11_01_00_00/xdctools_3_55_02_22_core/xs" --xdcpath="C:/ti/processor_sdk_rtos_am57xx_11_01_00_00/openmp_dsp_am57xx_2_06_03_00/packages;C:/ti/processor_sdk_rtos_am57xx_11_01_00_00/pdk_am57xx_1_0_21/packages;C:/ti/processor_sdk_rtos_am57xx_11_01_00_00/xdctools_3_55_02_22_core/packages;C:/ti/processor_sdk_rtos_am57xx_11_01_00_00/edma3_lld_2_12_05_30E/packages;C:/ti/processor_sdk_rtos_am57xx_11_01_00_00/framework_components_3_40_02_07/packages;C:/ti/processor_sdk_rtos_am57xx_11_01_00_00/framework_components_3_40_02_07/examples;C:/ti/processor_sdk_rtos_am57xx_11_01_00_00/imglib_c66x_3_1_1_0/packages;C:/ti/processor_sdk_rtos_am57xx_11_01_00_00/ipc_3_52_00_00/packages;C:/ti/processor_sdk_rtos_am57xx_11_01_00_00/ndk_3_61_01_01/packages;C:/ti/processor_sdk_rtos_am57xx_11_01_00_00/bios_6_76_03_01/packages;C:/ti/processor_sdk_rtos_am57xx_11_01_00_00/uia_2_30_01_02/packages;C:/ti/processor_sdk_rtos_am57xx_11_01_00_00/xdais_7_24_00_04/packages;C:/ti/processor_sdk_rtos_am57xx_11_01_00_00/xdais_7_24_00_04/examples;C:/ti/processor_sdk_rtos_am57xx_11_01_00_00/xdctools_3_55_02_22_core/packages;" xdc.tools.configuro -o configPkg -t ti.targets.elf.C66 -p ti.platforms.evmAM572X -r release -c "C:/ti/ti-cgt-c6000_8.3.15" "$<"
	@echo 'Finished building: "$<"'
	@echo ' '

configPkg/linker.cmd: build-1204313621 ../abc.cfg
configPkg/compiler.opt: build-1204313621
configPkg: build-1204313621


