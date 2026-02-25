/* Copyright 2025 SICK AG. All rights reserved.
 *
 * Project: GenIStreamC
 * File:    GsMemoryBlock.h
 * Brief:   Functions supporting exchange of raw/unstructured memory blocks through the C API. */

#ifndef GS_MEMORY_BLOCK_H_INCLUDED
#define GS_MEMORY_BLOCK_H_INCLUDED

#include "GsApi.h"

#include "GsError.h"

#if defined(__cplusplus)
namespace gsc
{
#endif

/*! \file
 *! \brief Functions supporting exchange of raw/unstructured memory blocks through the C API.
 */

/*! \brief Handle for memory block objects (see also \ref sec_api_handles). */
typedef struct GsMemoryBlockT* GsMemoryBlockH;

/*! \brief Retrieves the pointer to the memory block carried by the object.

    \details The function returns a constant pointer (const void*) to the data.
    The data is owned by the instance and is valid as long as the memory block handle remains valid 
    (and is not eventually modified using any memory block modification functions).

    \param[in] block Handle to the memory block being queried.
    \param[out] pErrorInfo Optional pointer to receive extended error info (see also \ref sec_error_handling).
    \return Constant pointer (const void*) to the data carried by the object.
    */
GS_API const void* gsMemoryBlockPtr(GsMemoryBlockH block, GsErrorH* pErrorInfo);

/*! \brief Retrieves the size of the memory block carried by the object.

    \param[in] block Handle to the memory block being queried.
    \param[out] pErrorInfo Optional pointer to receive extended error info (see also \ref sec_error_handling).
    \return Constant pointer (const void*) to the data carried by the object.
    */
GS_API size_t gsMemoryBlockSize(GsMemoryBlockH block, GsErrorH* pErrorInfo);

/*! \brief Releases the memory block handle obtained from a previous API call.

    \details After this point, the handle is invalid and cannot be used in any subsequent API call.
    Using it is considered undefined behavior (and can lead to crash).
    See also \ref sec_api_handles.
    Same as with most handle-release calls, the return value and extended error info is provided
    for info purposes, although the application cannot do much with the problem if such function fails
    during the cleanup, except perhaps for logging such problem. See also \ref sec_error_handling.

    \param[in] block Handle to be released.
    \param[out] pErrorInfo Optional pointer to receive extended error info (see also \ref sec_error_handling).
    \return Success of the operation (see also \ref sec_error_handling).
    */
GS_API GsRet gsMemoryBlockRelease(GsMemoryBlockH block, GsErrorH* pErrorInfo);

#ifdef __cplusplus
} /* namespace gsc */
#endif

#endif /* GS_MEMORY_BLOCK_H_INCLUDED */
