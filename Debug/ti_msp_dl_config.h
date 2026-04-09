/*
 * Copyright (c) 2023, Texas Instruments Incorporated - http://www.ti.com
 * All rights reserved.
 *
 * Redistribution and use in source and binary forms, with or without
 * modification, are permitted provided that the following conditions
 * are met:
 *
 * *  Redistributions of source code must retain the above copyright
 *    notice, this list of conditions and the following disclaimer.
 *
 * *  Redistributions in binary form must reproduce the above copyright
 *    notice, this list of conditions and the following disclaimer in the
 *    documentation and/or other materials provided with the distribution.
 *
 * *  Neither the name of Texas Instruments Incorporated nor the names of
 *    its contributors may be used to endorse or promote products derived
 *    from this software without specific prior written permission.
 *
 * THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS "AS IS"
 * AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO,
 * THE IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR
 * PURPOSE ARE DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT OWNER OR
 * CONTRIBUTORS BE LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL,
 * EXEMPLARY, OR CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT LIMITED TO,
 * PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES; LOSS OF USE, DATA, OR PROFITS;
 * OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND ON ANY THEORY OF LIABILITY,
 * WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT (INCLUDING NEGLIGENCE OR
 * OTHERWISE) ARISING IN ANY WAY OUT OF THE USE OF THIS SOFTWARE,
 * EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
 */

/*
 *  ============ ti_msp_dl_config.h =============
 *  Configured MSPM0 DriverLib module declarations
 *
 *  DO NOT EDIT - This file is generated for the MSPM0G350X
 *  by the SysConfig tool.
 */
#ifndef ti_msp_dl_config_h
#define ti_msp_dl_config_h

#define CONFIG_MSPM0G350X
#define CONFIG_MSPM0G3507

#if defined(__ti_version__) || defined(__TI_COMPILER_VERSION__)
#define SYSCONFIG_WEAK __attribute__((weak))
#elif defined(__IAR_SYSTEMS_ICC__)
#define SYSCONFIG_WEAK __weak
#elif defined(__GNUC__)
#define SYSCONFIG_WEAK __attribute__((weak))
#endif

#include <ti/devices/msp/msp.h>
#include <ti/driverlib/driverlib.h>
#include <ti/driverlib/m0p/dl_core.h>

#ifdef __cplusplus
extern "C" {
#endif

/*
 *  ======== SYSCFG_DL_init ========
 *  Perform all required MSP DL initialization
 *
 *  This function should be called once at a point before any use of
 *  MSP DL.
 */


/* clang-format off */

#define POWER_STARTUP_DELAY                                                (16)


#define CPUCLK_FREQ                                                     32000000



/* Defines for MOTOR_PWM_0 */
#define MOTOR_PWM_0_INST                                                   TIMA1
#define MOTOR_PWM_0_INST_IRQHandler                             TIMA1_IRQHandler
#define MOTOR_PWM_0_INST_INT_IRQN                               (TIMA1_INT_IRQn)
#define MOTOR_PWM_0_INST_CLK_FREQ                                       32000000
/* GPIO defines for channel 0 */
#define GPIO_MOTOR_PWM_0_C0_PORT                                           GPIOB
#define GPIO_MOTOR_PWM_0_C0_PIN                                    DL_GPIO_PIN_4
#define GPIO_MOTOR_PWM_0_C0_IOMUX                                (IOMUX_PINCM17)
#define GPIO_MOTOR_PWM_0_C0_IOMUX_FUNC               IOMUX_PINCM17_PF_TIMA1_CCP0
#define GPIO_MOTOR_PWM_0_C0_IDX                              DL_TIMER_CC_0_INDEX
/* GPIO defines for channel 1 */
#define GPIO_MOTOR_PWM_0_C1_PORT                                           GPIOB
#define GPIO_MOTOR_PWM_0_C1_PIN                                    DL_GPIO_PIN_1
#define GPIO_MOTOR_PWM_0_C1_IOMUX                                (IOMUX_PINCM13)
#define GPIO_MOTOR_PWM_0_C1_IOMUX_FUNC               IOMUX_PINCM13_PF_TIMA1_CCP1
#define GPIO_MOTOR_PWM_0_C1_IDX                              DL_TIMER_CC_1_INDEX

/* Defines for MOTOR_PWM_1 */
#define MOTOR_PWM_1_INST                                                   TIMG7
#define MOTOR_PWM_1_INST_IRQHandler                             TIMG7_IRQHandler
#define MOTOR_PWM_1_INST_INT_IRQN                               (TIMG7_INT_IRQn)
#define MOTOR_PWM_1_INST_CLK_FREQ                                       32000000
/* GPIO defines for channel 0 */
#define GPIO_MOTOR_PWM_1_C0_PORT                                           GPIOA
#define GPIO_MOTOR_PWM_1_C0_PIN                                   DL_GPIO_PIN_26
#define GPIO_MOTOR_PWM_1_C0_IOMUX                                (IOMUX_PINCM59)
#define GPIO_MOTOR_PWM_1_C0_IOMUX_FUNC               IOMUX_PINCM59_PF_TIMG7_CCP0
#define GPIO_MOTOR_PWM_1_C0_IDX                              DL_TIMER_CC_0_INDEX
/* GPIO defines for channel 1 */
#define GPIO_MOTOR_PWM_1_C1_PORT                                           GPIOB
#define GPIO_MOTOR_PWM_1_C1_PIN                                   DL_GPIO_PIN_19
#define GPIO_MOTOR_PWM_1_C1_IOMUX                                (IOMUX_PINCM45)
#define GPIO_MOTOR_PWM_1_C1_IOMUX_FUNC               IOMUX_PINCM45_PF_TIMG7_CCP1
#define GPIO_MOTOR_PWM_1_C1_IDX                              DL_TIMER_CC_1_INDEX



/* Defines for TIMER_ULTRASONIC */
#define TIMER_ULTRASONIC_INST                                            (TIMA0)
#define TIMER_ULTRASONIC_INST_IRQHandler                        TIMA0_IRQHandler
#define TIMER_ULTRASONIC_INST_INT_IRQN                          (TIMA0_INT_IRQn)
#define TIMER_ULTRASONIC_INST_LOAD_VALUE                                (15999U)




/* Defines for I2C_ICM20943 */
#define I2C_ICM20943_INST                                                   I2C0
#define I2C_ICM20943_INST_IRQHandler                             I2C0_IRQHandler
#define I2C_ICM20943_INST_INT_IRQN                                 I2C0_INT_IRQn
#define I2C_ICM20943_BUS_SPEED_HZ                                         400000
#define GPIO_I2C_ICM20943_SDA_PORT                                         GPIOA
#define GPIO_I2C_ICM20943_SDA_PIN                                 DL_GPIO_PIN_28
#define GPIO_I2C_ICM20943_IOMUX_SDA                               (IOMUX_PINCM3)
#define GPIO_I2C_ICM20943_IOMUX_SDA_FUNC                IOMUX_PINCM3_PF_I2C0_SDA
#define GPIO_I2C_ICM20943_SCL_PORT                                         GPIOA
#define GPIO_I2C_ICM20943_SCL_PIN                                 DL_GPIO_PIN_31
#define GPIO_I2C_ICM20943_IOMUX_SCL                               (IOMUX_PINCM6)
#define GPIO_I2C_ICM20943_IOMUX_SCL_FUNC                IOMUX_PINCM6_PF_I2C0_SCL


/* Defines for UART_4G_GPS */
#define UART_4G_GPS_INST                                                   UART2
#define UART_4G_GPS_INST_FREQUENCY                                      32000000
#define UART_4G_GPS_INST_IRQHandler                             UART2_IRQHandler
#define UART_4G_GPS_INST_INT_IRQN                                 UART2_INT_IRQn
#define GPIO_UART_4G_GPS_RX_PORT                                           GPIOB
#define GPIO_UART_4G_GPS_TX_PORT                                           GPIOB
#define GPIO_UART_4G_GPS_RX_PIN                                   DL_GPIO_PIN_16
#define GPIO_UART_4G_GPS_TX_PIN                                   DL_GPIO_PIN_17
#define GPIO_UART_4G_GPS_IOMUX_RX                                (IOMUX_PINCM33)
#define GPIO_UART_4G_GPS_IOMUX_TX                                (IOMUX_PINCM43)
#define GPIO_UART_4G_GPS_IOMUX_RX_FUNC                 IOMUX_PINCM33_PF_UART2_RX
#define GPIO_UART_4G_GPS_IOMUX_TX_FUNC                 IOMUX_PINCM43_PF_UART2_TX
#define UART_4G_GPS_BAUD_RATE                                           (115200)
#define UART_4G_GPS_IBRD_32_MHZ_115200_BAUD                                 (17)
#define UART_4G_GPS_FBRD_32_MHZ_115200_BAUD                                 (23)
/* Defines for UART_XDS_PC */
#define UART_XDS_PC_INST                                                   UART0
#define UART_XDS_PC_INST_FREQUENCY                                      32000000
#define UART_XDS_PC_INST_IRQHandler                             UART0_IRQHandler
#define UART_XDS_PC_INST_INT_IRQN                                 UART0_INT_IRQn
#define GPIO_UART_XDS_PC_RX_PORT                                           GPIOA
#define GPIO_UART_XDS_PC_TX_PORT                                           GPIOA
#define GPIO_UART_XDS_PC_RX_PIN                                   DL_GPIO_PIN_11
#define GPIO_UART_XDS_PC_TX_PIN                                   DL_GPIO_PIN_10
#define GPIO_UART_XDS_PC_IOMUX_RX                                (IOMUX_PINCM22)
#define GPIO_UART_XDS_PC_IOMUX_TX                                (IOMUX_PINCM21)
#define GPIO_UART_XDS_PC_IOMUX_RX_FUNC                 IOMUX_PINCM22_PF_UART0_RX
#define GPIO_UART_XDS_PC_IOMUX_TX_FUNC                 IOMUX_PINCM21_PF_UART0_TX
#define UART_XDS_PC_BAUD_RATE                                           (115200)
#define UART_XDS_PC_IBRD_32_MHZ_115200_BAUD                                 (17)
#define UART_XDS_PC_FBRD_32_MHZ_115200_BAUD                                 (23)
/* Defines for UART_K230 */
#define UART_K230_INST                                                     UART3
#define UART_K230_INST_FREQUENCY                                        32000000
#define UART_K230_INST_IRQHandler                               UART3_IRQHandler
#define UART_K230_INST_INT_IRQN                                   UART3_INT_IRQn
#define GPIO_UART_K230_RX_PORT                                             GPIOB
#define GPIO_UART_K230_TX_PORT                                             GPIOB
#define GPIO_UART_K230_RX_PIN                                     DL_GPIO_PIN_13
#define GPIO_UART_K230_TX_PIN                                     DL_GPIO_PIN_12
#define GPIO_UART_K230_IOMUX_RX                                  (IOMUX_PINCM30)
#define GPIO_UART_K230_IOMUX_TX                                  (IOMUX_PINCM29)
#define GPIO_UART_K230_IOMUX_RX_FUNC                   IOMUX_PINCM30_PF_UART3_RX
#define GPIO_UART_K230_IOMUX_TX_FUNC                   IOMUX_PINCM29_PF_UART3_TX
#define UART_K230_BAUD_RATE                                             (115200)
#define UART_K230_IBRD_32_MHZ_115200_BAUD                                   (17)
#define UART_K230_FBRD_32_MHZ_115200_BAUD                                   (23)




/* Defines for SPI_OLED */
#define SPI_OLED_INST                                                      SPI1
#define SPI_OLED_INST_IRQHandler                                SPI1_IRQHandler
#define SPI_OLED_INST_INT_IRQN                                    SPI1_INT_IRQn
#define GPIO_SPI_OLED_PICO_PORT                                           GPIOB
#define GPIO_SPI_OLED_PICO_PIN                                   DL_GPIO_PIN_15
#define GPIO_SPI_OLED_IOMUX_PICO                                (IOMUX_PINCM32)
#define GPIO_SPI_OLED_IOMUX_PICO_FUNC                IOMUX_PINCM32_PF_SPI1_PICO
/* GPIO configuration for SPI_OLED */
#define GPIO_SPI_OLED_SCLK_PORT                                           GPIOB
#define GPIO_SPI_OLED_SCLK_PIN                                    DL_GPIO_PIN_9
#define GPIO_SPI_OLED_IOMUX_SCLK                                (IOMUX_PINCM26)
#define GPIO_SPI_OLED_IOMUX_SCLK_FUNC                IOMUX_PINCM26_PF_SPI1_SCLK
#define GPIO_SPI_OLED_CS0_PORT                                            GPIOB
#define GPIO_SPI_OLED_CS0_PIN                                     DL_GPIO_PIN_6
#define GPIO_SPI_OLED_IOMUX_CS0                                 (IOMUX_PINCM23)
#define GPIO_SPI_OLED_IOMUX_CS0_FUNC                  IOMUX_PINCM23_PF_SPI1_CS0
#define GPIO_SPI_OLED_CD_PORT                                             GPIOA
#define GPIO_SPI_OLED_CD_PIN                                     DL_GPIO_PIN_25
#define GPIO_SPI_OLED_IOMUX_CD                                  (IOMUX_PINCM55)
#define GPIO_SPI_OLED_IOMUX_CD_FUNC          IOMUX_PINCM55_PF_SPI1_CS3_CD_POCI3



/* Port definition for Pin Group GPIO_OLED */
#define GPIO_OLED_PORT                                                   (GPIOB)

/* Defines for PIN_RES: GPIOB.0 with pinCMx 12 on package pin 47 */
#define GPIO_OLED_PIN_RES_PIN                                    (DL_GPIO_PIN_0)
#define GPIO_OLED_PIN_RES_IOMUX                                  (IOMUX_PINCM12)
/* Port definition for Pin Group GPIO_MOTOR */
#define GPIO_MOTOR_PORT                                                  (GPIOB)

/* Defines for MORTOR_STBY: GPIOB.7 with pinCMx 24 on package pin 59 */
#define GPIO_MOTOR_MORTOR_STBY_PIN                               (DL_GPIO_PIN_7)
#define GPIO_MOTOR_MORTOR_STBY_IOMUX                             (IOMUX_PINCM24)
/* Port definition for Pin Group GPIO_KEY */
#define GPIO_KEY_PORT                                                    (GPIOB)

/* Defines for KEY_S3: GPIOB.21 with pinCMx 49 on package pin 20 */
// groups represented: ["GPIO_ICM20943","GPIO_KEY"]
// pins affected: ["PIN_INT","KEY_S3"]
#define GPIO_MULTIPLE_GPIOB_INT_IRQN                            (GPIOB_INT_IRQn)
#define GPIO_MULTIPLE_GPIOB_INT_IIDX            (DL_INTERRUPT_GROUP1_IIDX_GPIOB)
#define GPIO_KEY_KEY_S3_IIDX                                (DL_GPIO_IIDX_DIO21)
#define GPIO_KEY_KEY_S3_PIN                                     (DL_GPIO_PIN_21)
#define GPIO_KEY_KEY_S3_IOMUX                                    (IOMUX_PINCM49)
/* Port definition for Pin Group GPIO_ICM20943 */
#define GPIO_ICM20943_PORT                                               (GPIOB)

/* Defines for PIN_INT: GPIOB.20 with pinCMx 48 on package pin 19 */
#define GPIO_ICM20943_PIN_INT_IIDX                          (DL_GPIO_IIDX_DIO20)
#define GPIO_ICM20943_PIN_INT_PIN                               (DL_GPIO_PIN_20)
#define GPIO_ICM20943_PIN_INT_IOMUX                              (IOMUX_PINCM48)
/* Defines for GPIO_FL_0: GPIOB.5 with pinCMx 18 on package pin 53 */
#define GPIO_TB6612_GPIO_FL_0_PORT                                       (GPIOB)
#define GPIO_TB6612_GPIO_FL_0_PIN                                (DL_GPIO_PIN_5)
#define GPIO_TB6612_GPIO_FL_0_IOMUX                              (IOMUX_PINCM18)
/* Defines for GPIO_FL_1: GPIOB.11 with pinCMx 28 on package pin 63 */
#define GPIO_TB6612_GPIO_FL_1_PORT                                       (GPIOB)
#define GPIO_TB6612_GPIO_FL_1_PIN                               (DL_GPIO_PIN_11)
#define GPIO_TB6612_GPIO_FL_1_IOMUX                              (IOMUX_PINCM28)
/* Defines for GPIO_FR_0: GPIOB.10 with pinCMx 27 on package pin 62 */
#define GPIO_TB6612_GPIO_FR_0_PORT                                       (GPIOB)
#define GPIO_TB6612_GPIO_FR_0_PIN                               (DL_GPIO_PIN_10)
#define GPIO_TB6612_GPIO_FR_0_IOMUX                              (IOMUX_PINCM27)
/* Defines for GPIO_FR_1: GPIOA.14 with pinCMx 36 on package pin 7 */
#define GPIO_TB6612_GPIO_FR_1_PORT                                       (GPIOA)
#define GPIO_TB6612_GPIO_FR_1_PIN                               (DL_GPIO_PIN_14)
#define GPIO_TB6612_GPIO_FR_1_IOMUX                              (IOMUX_PINCM36)
/* Defines for GPIO_BL_0: GPIOA.7 with pinCMx 14 on package pin 49 */
#define GPIO_TB6612_GPIO_BL_0_PORT                                       (GPIOA)
#define GPIO_TB6612_GPIO_BL_0_PIN                                (DL_GPIO_PIN_7)
#define GPIO_TB6612_GPIO_BL_0_IOMUX                              (IOMUX_PINCM14)
/* Defines for GPIO_BL_1: GPIOA.12 with pinCMx 34 on package pin 5 */
#define GPIO_TB6612_GPIO_BL_1_PORT                                       (GPIOA)
#define GPIO_TB6612_GPIO_BL_1_PIN                               (DL_GPIO_PIN_12)
#define GPIO_TB6612_GPIO_BL_1_IOMUX                              (IOMUX_PINCM34)
/* Defines for GPIO_BR_0: GPIOA.24 with pinCMx 54 on package pin 25 */
#define GPIO_TB6612_GPIO_BR_0_PORT                                       (GPIOA)
#define GPIO_TB6612_GPIO_BR_0_PIN                               (DL_GPIO_PIN_24)
#define GPIO_TB6612_GPIO_BR_0_IOMUX                              (IOMUX_PINCM54)
/* Defines for GPIO_BR_1: GPIOA.17 with pinCMx 39 on package pin 10 */
#define GPIO_TB6612_GPIO_BR_1_PORT                                       (GPIOA)
#define GPIO_TB6612_GPIO_BR_1_PIN                               (DL_GPIO_PIN_17)
#define GPIO_TB6612_GPIO_BR_1_IOMUX                              (IOMUX_PINCM39)
/* Defines for PIN_TRIG: GPIOB.8 with pinCMx 25 on package pin 60 */
#define GPIO_ULTRASONIC_PIN_TRIG_PORT                                    (GPIOB)
#define GPIO_ULTRASONIC_PIN_TRIG_PIN                             (DL_GPIO_PIN_8)
#define GPIO_ULTRASONIC_PIN_TRIG_IOMUX                           (IOMUX_PINCM25)
/* Defines for PIN_ECHO: GPIOA.15 with pinCMx 37 on package pin 8 */
#define GPIO_ULTRASONIC_PIN_ECHO_PORT                                    (GPIOA)
#define GPIO_ULTRASONIC_PIN_ECHO_PIN                            (DL_GPIO_PIN_15)
#define GPIO_ULTRASONIC_PIN_ECHO_IOMUX                           (IOMUX_PINCM37)
/* Port definition for Pin Group GPIO_SOFT_OLED */
#define GPIO_SOFT_OLED_PORT                                              (GPIOB)

/* Defines for PIN_SCL: GPIOB.23 with pinCMx 51 on package pin 22 */
#define GPIO_SOFT_OLED_PIN_SCL_PIN                              (DL_GPIO_PIN_23)
#define GPIO_SOFT_OLED_PIN_SCL_IOMUX                             (IOMUX_PINCM51)
/* Defines for PIN_SDA: GPIOB.22 with pinCMx 50 on package pin 21 */
#define GPIO_SOFT_OLED_PIN_SDA_PIN                              (DL_GPIO_PIN_22)
#define GPIO_SOFT_OLED_PIN_SDA_IOMUX                             (IOMUX_PINCM50)

/* clang-format on */

void SYSCFG_DL_init(void);
void SYSCFG_DL_initPower(void);
void SYSCFG_DL_GPIO_init(void);
void SYSCFG_DL_SYSCTL_init(void);
void SYSCFG_DL_MOTOR_PWM_0_init(void);
void SYSCFG_DL_MOTOR_PWM_1_init(void);
void SYSCFG_DL_TIMER_ULTRASONIC_init(void);
void SYSCFG_DL_I2C_ICM20943_init(void);
void SYSCFG_DL_UART_4G_GPS_init(void);
void SYSCFG_DL_UART_XDS_PC_init(void);
void SYSCFG_DL_UART_K230_init(void);
void SYSCFG_DL_SPI_OLED_init(void);


bool SYSCFG_DL_saveConfiguration(void);
bool SYSCFG_DL_restoreConfiguration(void);

#ifdef __cplusplus
}
#endif

#endif /* ti_msp_dl_config_h */
