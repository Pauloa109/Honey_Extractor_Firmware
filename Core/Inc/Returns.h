/********************************************************************************
  * @file   Returns.h
  * @brief  his file contains all the definitions for the 
  *         return values of the functions
  ******************************************************************************/
/*
***************************************************************************
* Defines
***************************************************************************
*/
#ifndef __RETURNS_H__
#define __RETURNS_H__

typedef enum{

  /**************** System Returns ****************/
  /* All Ok */
  RETURN_OK,
  /* Not Ok */
  RETURN_ERROR,
  /* Not Allocated */
  RETURN_NOT_ALOCATED,
  /* Null Pointer */
  RETURN_NULL_PTR

} et_Return;

#endif /* __RETURNS_H__ */