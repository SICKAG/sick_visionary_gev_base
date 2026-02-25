/* Copyright 2025 SICK AG. All rights reserved.
 *
 * Project: GenIStreamC
 * File:    GsSubscription.h
 * Brief:   Functions related to event notification subscriptions. */

#ifndef GS_SUBSCRIPTION_H_INCLUDED
#define GS_SUBSCRIPTION_H_INCLUDED

#include "GsApi.h"

#include "GsError.h"

#if defined(__cplusplus)
namespace gsc
{
#endif

/*! \file
 *! \brief Functions related to event notification subscriptions.
 */

/*! \brief Handle for a subscription object controlling event notification subscriptions (see also \ref sec_api_handles).

    \details Allows to control lifetime of the subscription - as soon as the handle is released, unsubscription occurs 
    and notifications end. */
typedef struct GsSubscriptionT* GsSubscriptionH;

/*! \brief Releases the subscription handle obtained from a previous API call.

    \details After this point, the handle is invalid and cannot be used in any subsequent API call.
    Using it is considered undefined behavior (and can lead to crash).
    See also \ref sec_api_handles.
    Same as with most handle-release calls, the return value and extended error info is provided
    for info purposes, although the application cannot do much with the problem if such function fails
    during the cleanup, except perhaps for logging such problem. See also \ref sec_error_handling.

    \param[in] subscription Handle to be released.
    \param[out] pErrorInfo Optional pointer to receive extended error info (see also \ref sec_error_handling).
    \return Success of the operation (see also \ref sec_error_handling).
    */
GS_API GsRet gsSubscriptionRelease(GsSubscriptionH subscription, GsErrorH* pErrorInfo);

#ifdef __cplusplus
} /* end of namespace gsc */
#endif

#endif /* GS_SUBSCRIPTION_H_INCLUDED */
