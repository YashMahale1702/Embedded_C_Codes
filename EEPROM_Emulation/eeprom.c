#include <stdio.h>
#include <stdint.h>
#include <string.h>


#define ALIGN4(x)           (((x + 3)/4) * 4)
#define CRC()               (0x11223344UL)

uint8_t eeprom_write(uint16_t key, uint16_t length, uint8_t *data){

    uint32_t crc = 0x11223344;

    // total length
    uint32_t total_length = sizeof(key) +sizeof(length) + length + sizeof(crc);
    uint32_t aligned_length = ALIGN4(total_length);

    // local buffer with the contructed data
    uint8_t buffer[aligned_length];

    // set the entire Buffer with 0xFF, which also cover the padding required
    memset(buffer, 0xFF, aligned_length);

    // Add the key, length, data
    memcpy(buffer, &key, sizeof(key));
    memcpy(buffer + 2, &length, sizeof(length));
    memcpy(buffer + 4, data, length);

    // compute the CRC and add it to the buffer
    // compute CRC
    memcpy(buffer + aligned_length - 4, &crc, sizeof(crc));

    for(uint8_t i = 0; i < aligned_length; i += 4){
        uint32_t word = *((uint32_t *)(buffer + i));
        printf("Word : 0x%08X\n", word);
    }

    printf("Complete Buffer Hex: ");
    for(uint8_t i = 0; i < aligned_length; i++){
        printf("%02X", buffer[i]);
    }
    printf("\n");

    return 0;
}   


uint16_t eeprom_read(uint8_t *inBuffer, uint8_t *outData){
    // should capture the data and put it in te buffer if the crc is valid and other conditions

    uint16_t key, length;
    uint32_t crc;
    
    memcpy(&key, inBuffer, sizeof(key));
    memcpy(&length, inBuffer + 2, sizeof(length));
    memcpy(outData, inBuffer + 4, length);
    
    uint32_t aligned_length = ALIGN4((4 + 4 + length));
    // get the crc
    memcpy(&crc, inBuffer + aligned_length - 4, sizeof(crc));
    
    // compute the crc using CRC method
    uint32_t crc_computed = CRC();

    if(crc_computed == crc){
        return length; // for success
    }else{
        return 0;
    }

} 

int main(){

    eeprom_write(0x01, 11, "Hello world");
    
    uint8_t *data;
    // 0B0048656C6C6F20776F726C64FF44332211
    uint8_t inBuffer[] = {
        0x01, 0x00, // key = 0x0001
        0x0B, 0x00, // length = 11
        0x48,0x65,0x6C,0x6C,0x6F,0x20,0x77,0x6F,0x72,0x6C,0x64, // "Hello world"
        0xFF, // padding to 4-byte align
        0x44,0x33,0x22,0x11 // CRC
    };
    
    uint16_t len = eeprom_read(inBuffer, data);
    if(len == 0){
        printf("Data is invalid");
    }else{
        printf("Complete Data from Hex: ");
        for(uint8_t i = 0; i < len; i++){
            printf("%02X", data[i]);
        }
        printf("\n");
    }
    
}