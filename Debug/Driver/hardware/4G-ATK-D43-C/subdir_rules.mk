################################################################################
# Automatically-generated file. Do not edit!
################################################################################

SHELL = cmd.exe

# Each subdirectory must supply rules for building sources it contributes
Driver/hardware/4G-ATK-D43-C/%.o: ../Driver/hardware/4G-ATK-D43-C/%.c $(GEN_OPTS) | $(GEN_FILES) $(GEN_MISC_FILES)
	@echo 'Building file: "$<"'
	@echo 'Invoking: Arm Compiler'
	"D:/CCS-IDE/ccs/tools/compiler/ti-cgt-armllvm_4.0.3.LTS/bin/tiarmclang.exe" -c @"device.opt"  -march=thumbv6m -mcpu=cortex-m0plus -mfloat-abi=soft -mlittle-endian -mthumb -O0 -I"C:/Users/aaa/workspace_ccstheia/empty_LP_MSPM0G3507_nortos_ticlang" -I"C:/Users/aaa/workspace_ccstheia/empty_LP_MSPM0G3507_nortos_ticlang/Debug" -I"D:/CCS-IDE/mspm0_sdk_2_05_00_05/source/third_party/CMSIS/Core/Include" -I"D:/CCS-IDE/mspm0_sdk_2_05_00_05/source" -gdwarf-3 -MMD -MP -MF"Driver/hardware/4G-ATK-D43-C/$(basename $(<F)).d_raw" -MT"$(@)"  $(GEN_OPTS__FLAG) -o"$@" "$<"
	@echo 'Finished building: "$<"'
	@echo ' '


