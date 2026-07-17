/********************************************************************************
  * @file   Memory.h
  * @brief  this file contains all the function prototypes for
  *          the Memory.c file
  ******************************************************************************/

#ifndef __MEMORY_H__
#define __MEMORY_H__

/*****************************************************************************/
/** Includes                                                                 */
/*****************************************************************************/

#include <stdint.h>

/*****************************************************************************/
/** Function Prototypes                                                      */
/*****************************************************************************/

/**
 * @brief   Write data to a specific memory address.
 * 
 * @param[in]  start_address   The starting address to write data to.
 * @param[in]  buffer_ptr      A pointer to the buffer containing the data to write.
 * @param[in]  num_bytes       The number of bytes to write.
 *
 * @return  None.
 */
void Write_to_Memory(uint32_t start_address, const void *buffer_ptr, uint32_t num_bytes);

/**
 * @brief   Read data from a specific memory address.
 * 
 * @param[in]  start_address   The starting address to read data from.
 * @param[in]  number_of_bytes The number of bytes to read.
 * @param[in]  buffer_ptr      A pointer to the buffer where the data will be stored.
 *
 * @return  None.
 */
void Read_from_Memory(uint32_t start_address, uint32_t number_of_bytes,
                                                    uint16_t *buffer_ptr);

#endif /* __MEMORY_H__ */