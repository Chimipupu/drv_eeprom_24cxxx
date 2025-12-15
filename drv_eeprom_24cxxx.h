/**
 * @file drv_eeprom_24cxxx.h
 * @author Chimipupu(https://github.com/Chimipupu)
 * @brief 24Cxxx EEPROMドライバ(for picosdk)
 * @version 0.1
 * @date 2025-12-16
 * 
 * @copyright Copyright (c) 2025 Chimipupu All Rights Reserved.
 * 
 */

#ifndef DRV_EEPROM_24CXXX_H
#define DRV_EEPROM_24CXXX_H

#include <stdint.h>
#include <stdbool.h>
#include "hardware/i2c.h"

#define E2P_I2C_ADDR_0x50     0x50 // 24Cxxx EEPROM I2Cスレーブアドレス: 0x50(A0/A1/A2 = GND)
#define E2P_I2C_ADDR_0x51     0x51 // 24Cxxx EEPROM I2Cスレーブアドレス: 0x51(A0 = VCC, A1/A2 = GND)
#define E2P_I2C_ADDR_0x52     0x52 // 24Cxxx EEPROM I2Cスレーブアドレス: 0x52(A0/A1 = VCC, A2 = GND)
#define E2P_I2C_ADDR_0x53     0x53 // 24Cxxx EEPROM I2Cスレーブアドレス: 0x53(A0/A1/A2 = VCC)

// [コンパイルスイッチ]
#define E2P_USE_24C256      // 24C256 EEPROMを使用する場合有効化
#define E2P_USE_24C512      // 24C512 EEPROMを使用する場合有効化

#ifdef E2P_USE_24C256
#define E2P_SIZE              32768 // 24C256 EEPROM サイズ(Byte)
#define E2P_PAGE_SIZE         64    // 24C256 EEPROM ページサイズ
#define E2P_PAGE_CNT          (E2P_SIZE / E2P_PAGE_SIZE)
#else
#define E2P_SIZE              65536 // 24C512 EEPROM サイズ(Byte)
#define E2P_PAGE_SIZE         128   // 24C512 EEPROM ページサイズ
#define E2P_PAGE_CNT          (E2P_SIZE / E2P_PAGE_SIZE)
#endif

typedef struct {
    i2c_inst_t *p_i2c; // 使用するI2Cインスタンス (i2c0 or i2c1)
    uint8_t addr;    // I2Cデバイスアドレス
} e2p_24cxxx_config_t;

// 関数プロトタイプ
void e2p_init(e2p_24cxxx_config_t *p_dev);
bool e2p_write_byte(e2p_24cxxx_config_t *dev, uint16_t mem_addr, uint8_t data);
bool e2p_read_byte(e2p_24cxxx_config_t *dev, uint16_t mem_addr, uint8_t *data);
bool e2p_write_buffer(e2p_24cxxx_config_t *dev, uint16_t mem_addr, uint8_t *data, size_t len);
bool e2p_read_buffer(e2p_24cxxx_config_t *dev, uint16_t mem_addr, uint8_t *data, size_t len);
void e2p_test(void);

#endif // DRV_EEPROM_24CXXX_H