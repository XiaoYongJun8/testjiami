/**
  ==============================================================================
  * @file    cryption.c
  * @author  麦豆健康
  * @brief   数据加密、解密(IAP升级用)
  *
  ==============================================================================
*/

#include "cryption.h"


/**
 * @brief			根据种子数据，生成解密数据
 * @param			32位种子数据，由随机数产生
 * @retval
 */
uint32_t Decode_Calculate( uint32_t seed )
{
    uint8_t Const[4];
    uint8_t Seed[4];
    uint8_t Key[4], Key1[4], Key2[4];
    uint8_t i = 0, j = 3;
    uint32_t wKey;

    Seed[0] = ( uint8_t )( ( seed & 0xff000000 ) >> 24 );
    Seed[1] = ( uint8_t )( ( seed & 0x00ff0000 ) >> 16 );
    Seed[2] = ( uint8_t )( ( seed & 0x0000ff00 ) >> 8 );
    Seed[3] = ( uint8_t )( seed & 0x000000ff );

    Const[3] = ( uint8_t )( ( 0x20130116 & 0xff000000 ) >> 24 );
    Const[2] = ( uint8_t )( ( 0x20130116 & 0x00ff0000 ) >> 16 );
    Const[1] = ( uint8_t )( ( 0x20130116 & 0x0000ff00 ) >> 8 );
    Const[0] = ( uint8_t )( 0x20130116 & 0x000000ff );

    for ( i = 0; i < 4; i++ )
    {
        Key1[i] = Seed[i] ^ Const[i];
        Key2[i] = Seed[j] ^ Const[i];
        Key[i] = ( uint8_t )( Key1[i] + Key2[i] );
        j--;
    }
    wKey = ( ( ( ( uint32_t )Key[3] ) & 0x000000ff ) + ( ( uint32_t )( Key[2] << 8 ) & 0x0000ff00 ) \
             +( ( uint32_t )( Key[1] << 16 ) & 0x00ff0000 ) + ( ( uint32_t )( Key[0] << 24 ) & 0xff000000 ) );
    return wKey;
}


