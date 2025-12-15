/**
 * @file drv_eeprom_24cxxx.c
 * @author Chimipupu(https://github.com/Chimipupu)
 * @brief 24CXxxx EEPROMドライバ(for picosdk)
 * @version 0.1
 * @date 2025-12-16
 * 
 * @copyright Copyright (c) 2025 Chimipupu All Rights Reserved.
 * 
 */

#include "drv_eeprom_24cxxx.h"

#include <stdio.h>
#include <string.h>
#include <stdint.h>
#include "pico/stdlib.h"

#include "app_main.h"
// --------------------------------------------------------------------------
static e2p_24cxxx_config_t s_e2p_config;

// --------------------------------------------------------------------------
void e2p_init(e2p_24cxxx_config_t *p_dev)
{
    s_e2p_config.p_i2c = p_dev->p_i2c;
    s_e2p_config.addr = p_dev->addr;
}

// 1バイト書き込み
bool e2p_write_byte(e2p_24cxxx_config_t *dev, uint16_t mem_addr, uint8_t data)
{
    uint8_t buf[3];

    // 16ビットアドレスの上位・下位をセット
    buf[0] = (mem_addr >> 8) & 0xFF; // Address High
    buf[1] = mem_addr & 0xFF;        // Address Low
    buf[2] = data;                   // Data

    int ret = i2c_write_blocking(dev->p_i2c, dev->addr, buf, 3, false);

    // 書き込みサイクル待機 (最大5ms程度)
    sleep_ms(5);

    return (ret == 3);
}

// ランダムリード関数(1バイト読み込み)
bool e2p_read_byte(e2p_24cxxx_config_t *dev, uint16_t mem_addr, uint8_t *data)
{
    uint8_t addr_buf[2];
    addr_buf[0] = (mem_addr >> 8) & 0xFF;
    addr_buf[1] = mem_addr & 0xFF;

    // メモリアドレスを書き込む (nostop = true でバスを保持)
    int ret = i2c_write_blocking(dev->p_i2c, dev->addr, addr_buf, 2, true);
    if (ret != 2) return false;

    // データを読み込む
    ret = i2c_read_blocking(dev->p_i2c, dev->addr, data, 1, false);
    return (ret == 1);
}

// バッファ書き込み (ページ境界またぎの処理は簡易版として省略。必要なら実装追加が必要)
// 注意: ページサイズ(64byte)を超えて連続書き込みするとデータがラップアラウンドします。
bool e2p_write_buffer(e2p_24cxxx_config_t *dev, uint16_t mem_addr, uint8_t *data, size_t len)
{
    // I2C転送用に アドレス2バイト + データ分 のバッファを確保
    // ※組み込みでstack overflowが怖い場合は分割送信かstaticバッファを検討してください
    uint8_t buf[len + 2];

    buf[0] = (mem_addr >> 8) & 0xFF;
    buf[1] = mem_addr & 0xFF;
    memcpy(&buf[2], data, len);

    int ret = i2c_write_blocking(dev->p_i2c, dev->addr, buf, len + 2, false);

    sleep_ms(5); // 書き込み待機

    return (ret == (int)(len + 2));
}

// シーケンシャルリード関数
bool e2p_read_buffer(e2p_24cxxx_config_t *dev, uint16_t mem_addr, uint8_t *data, size_t len)
{
    uint8_t addr_buf[2];
    addr_buf[0] = (mem_addr >> 8) & 0xFF;
    addr_buf[1] = mem_addr & 0xFF;

    int ret = i2c_write_blocking(dev->p_i2c, dev->addr, addr_buf, 2, true);
    if (ret != 2) return false;

    ret = i2c_read_blocking(dev->p_i2c, dev->addr, data, len, false);
    return (ret == (int)len);
}

void e2p_test(void)
{
    bool ret;
    uint16_t i, mem_addr;
    e2p_24cxxx_config_t e2p_config;
    uint16_t target_addr = 0x0100;
    uint8_t write_val = 0xAB;
    uint8_t read_val = 0;
    uint8_t e2p_buf[E2P_PAGE_SIZE] = {0};

    e2p_config.p_i2c = i2c0;
    e2p_config.addr = E2P_I2C_ADDR_0x50;
    e2p_init(&e2p_config);
    printf("[EEPROM Test Start]\n");

    // シーケンシャルリードテスト
    printf("E2P Sequential Read Test:\n");
    for(i = 0; i < E2P_PAGE_CNT; i++)
    {
        mem_addr = i * E2P_PAGE_SIZE;
        ret = e2p_read_buffer(&e2p_config, mem_addr, e2p_buf, E2P_PAGE_SIZE);
        if(ret != false) {
            printf("Read EEPROM Data Page %d:\n", i);
            show_mem_dump((uint32_t)e2p_buf, E2P_PAGE_SIZE);
        } else {
            printf("Read Failed.\n");
        }
    }

    // ランダムリードテスト
    ret = e2p_read_byte(&e2p_config, target_addr, &read_val);
    if(ret != false) {
        printf("Read EEPROM @ 0x%04X: 0x%02X\n", target_addr, read_val);
    } else {
        printf("Read Failed.\n");
    }

    if(read_val != 0xAB) {
#if 1
        printf("Writing 0x%02X to address 0x%04X...\n", write_val, target_addr);
        ret = e2p_write_byte(&e2p_config, target_addr, write_val);
    if(ret != false) {
            printf("Write Success.\n");
        } else {
            printf("Write Failed.\n");
        }
#endif
    }
}