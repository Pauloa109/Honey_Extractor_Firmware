/********************************************************************************
  * @file   Menager.c
  * @brief  his file contains all the function to connect the modules to the 
  * Hardware
  ******************************************************************************/

/*****************************************************************************/
/** Includes                                                                 */
/*****************************************************************************/

/* Include header file. */
#include "Memory.h"
/* Include HAL header file. */
#include "stm32f1xx_hal.h"

/*****************************************************************************/
/** Private macros                                                           */
/*****************************************************************************/

/** @brief Convert 4 uint8_t values to 1 uint32_t value */
static inline void CONVERT_4UINT8_TO_1UINT32(uint8_t *buffer_ptr, uint32_t *compressed_data_ptr)
{
    *compressed_data_ptr =  ((uint32_t)buffer_ptr[0] )       |
                            ((uint32_t)buffer_ptr[1] << 8)   |
                            ((uint32_t)buffer_ptr[2] << 16)  |
                            ((uint32_t)buffer_ptr[3] << 24);
}

/*****************************************************************************/  
/** Public Functions                                                         */  
/*****************************************************************************/  

void Write_to_Memory(uint32_t start_address,
                     const void *buffer_ptr,
                     uint32_t num_bytes)
{
    FLASH_EraseInitTypeDef FlashErase;
    HAL_StatusTypeDef status;
    uint32_t pageError = 0;
    const uint8_t *data_ptr = (const uint8_t *)buffer_ptr;

    /* Calculate pages to erase */
    uint32_t end_address = start_address + num_bytes - 1;

    uint32_t num_pages =
        ((end_address - start_address) / FLASH_PAGE_SIZE) + 1;

    /* Calculate number of 32-bit words to write */
    uint32_t num_words = (num_bytes + 3U) / 4U;

    HAL_FLASH_Unlock();

    /* Erase Flash pages */
    FlashErase.TypeErase   = FLASH_TYPEERASE_PAGES;
    FlashErase.PageAddress = start_address;
    FlashErase.NbPages     = num_pages;

    status = HAL_FLASHEx_Erase(&FlashErase, &pageError);

    if (status != HAL_OK)
    {
        HAL_FLASH_Lock();
        return;
    }

    /* Program Flash */
    for (uint32_t i = 0; i < num_words; i++)
    {
        uint32_t data = 0xFFFFFFFFU;

        /* Pack up to 4 bytes into one word */
        for (uint32_t j = 0; j < 4; j++)
        {
            uint32_t index = (i * 4U) + j;

            if (index < num_bytes)
            {
                data &= ~(0xFFUL << (8U * j));
                data |= ((uint32_t)data_ptr[index] << (8U * j));
            }
        }

        status = HAL_FLASH_Program(
                    FLASH_TYPEPROGRAM_WORD,
                    start_address + (i * 4U),
                    data);

        if (status != HAL_OK)
        {
            break;
        }
    }

    HAL_FLASH_Lock();
}

void Read_from_Memory(uint32_t start_address, uint32_t number_of_bytes,
                                                    uint16_t *buffer_ptr)
{
    for (uint32_t i = 0; i < number_of_bytes; i += 2)
    {
        buffer_ptr[i / 2] = *(__IO uint16_t *)(start_address + i);
    }
}