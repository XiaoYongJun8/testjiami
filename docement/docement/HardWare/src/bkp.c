
/**
  ==============================================================================
  * @file    bkp.c
  * @author  麦豆健康
  * @brief   备份区域读写操作
  *
  ==============================================================================
*/

#include "bkp.h"

/**
 * @brief			BKP写入数据
 * @param			BKP寄存器代号
 * @param			待写入BKP的数据
 * @retval
 */
void BKP_Write_Data( bkp_data_register_enum register_number, uint16_t data )
{
    rcu_periph_clock_enable( RCU_BKPI );
    rcu_periph_clock_enable( RCU_PMU );
    pmu_backup_write_enable();
    bkp_write_data( register_number, data );
    pmu_backup_write_disable();
}


/**
 * @brief			BKP读取数据
 * @param			BKP寄存器代号
 * @retval
 */
uint16_t BKP_Read_Data( bkp_data_register_enum register_number )
{
    rcu_periph_clock_enable( RCU_BKPI );
    rcu_periph_clock_enable( RCU_PMU );
    pmu_backup_write_enable();
    return bkp_read_data( register_number );
}



