################################################################################
# Automatically-generated file. Do not edit!
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../source/adc_app.c \
../source/audio_controls.c \
../source/dac_app.c \
../source/main.c \
../source/semihost_hardfault.c \
../source/timer_app.c 

C_DEPS += \
./source/adc_app.d \
./source/audio_controls.d \
./source/dac_app.d \
./source/main.d \
./source/semihost_hardfault.d \
./source/timer_app.d 

OBJS += \
./source/adc_app.o \
./source/audio_controls.o \
./source/dac_app.o \
./source/main.o \
./source/semihost_hardfault.o \
./source/timer_app.o 


# Each subdirectory must supply rules for building sources it contributes
source/%.o: ../source/%.c source/subdir.mk
	@echo 'Building file: $<'
	@echo 'Invoking: MCU C Compiler'
	arm-none-eabi-gcc -std=gnu99 -D__REDLIB__ -DCPU_MCXN947VDF -DCPU_MCXN947VDF_cm33 -DCPU_MCXN947VDF_cm33_core0 -DMCUXPRESSO_SDK -DSDK_DEBUGCONSOLE=1 -DMCUX_META_BUILD -DCR_INTEGER_PRINTF -DPRINTF_FLOAT_ENABLE=0 -D__MCUXPRESSO -D__USE_CMSIS -DDEBUG -I"C:\Users\Oscar\Documents\MCUXpressoIDE_24.12.148\PDS\frdmmcxn947_dac_1_basic_cm33_core0\drivers" -I"C:\Users\Oscar\Documents\MCUXpressoIDE_24.12.148\PDS\frdmmcxn947_dac_1_basic_cm33_core0\CMSIS" -I"C:\Users\Oscar\Documents\MCUXpressoIDE_24.12.148\PDS\frdmmcxn947_dac_1_basic_cm33_core0\CMSIS\m-profile" -I"C:\Users\Oscar\Documents\MCUXpressoIDE_24.12.148\PDS\frdmmcxn947_dac_1_basic_cm33_core0\device" -I"C:\Users\Oscar\Documents\MCUXpressoIDE_24.12.148\PDS\frdmmcxn947_dac_1_basic_cm33_core0\device\periph" -I"C:\Users\Oscar\Documents\MCUXpressoIDE_24.12.148\PDS\frdmmcxn947_dac_1_basic_cm33_core0\utilities" -I"C:\Users\Oscar\Documents\MCUXpressoIDE_24.12.148\PDS\frdmmcxn947_dac_1_basic_cm33_core0\utilities\str" -I"C:\Users\Oscar\Documents\MCUXpressoIDE_24.12.148\PDS\frdmmcxn947_dac_1_basic_cm33_core0\utilities\debug_console_lite" -I"C:\Users\Oscar\Documents\MCUXpressoIDE_24.12.148\PDS\frdmmcxn947_dac_1_basic_cm33_core0\component\uart" -I"C:\Users\Oscar\Documents\MCUXpressoIDE_24.12.148\PDS\frdmmcxn947_dac_1_basic_cm33_core0\source" -I"C:\Users\Oscar\Documents\MCUXpressoIDE_24.12.148\PDS\frdmmcxn947_dac_1_basic_cm33_core0\board" -O0 -fno-common -g3 -gdwarf-4 -mcpu=cortex-m33 -c -ffunction-sections -fdata-sections -fno-builtin -imacros "C:\Users\Oscar\Documents\MCUXpressoIDE_24.12.148\PDS\frdmmcxn947_dac_1_basic_cm33_core0\source\mcux_config.h" -fmerge-constants -fmacro-prefix-map="$(<D)/"= -mcpu=cortex-m33 -mfpu=fpv5-sp-d16 -mfloat-abi=hard -mthumb -D__REDLIB__ -fstack-usage -specs=redlib.specs -MMD -MP -MF"$(@:%.o=%.d)" -MT"$(@:%.o=%.o)" -MT"$(@:%.o=%.d)" -o "$@" "$<"
	@echo 'Finished building: $<'
	@echo ' '


clean: clean-source

clean-source:
	-$(RM) ./source/adc_app.d ./source/adc_app.o ./source/audio_controls.d ./source/audio_controls.o ./source/dac_app.d ./source/dac_app.o ./source/main.d ./source/main.o ./source/semihost_hardfault.d ./source/semihost_hardfault.o ./source/timer_app.d ./source/timer_app.o

.PHONY: clean-source

