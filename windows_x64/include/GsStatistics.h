/* Copyright 2025 SICK AG. All rights reserved.
 *
 * Project: GenIStreamC
 * File:    GsStatistics.h
 * Brief:   Functions for accessing data stream statistics. */

#ifndef GS_STATISTICS_H_INCLUDED
#define GS_STATISTICS_H_INCLUDED

#include "GsApi.h"

#include "GsError.h"

#if defined(__cplusplus)
namespace gsc
{
#endif

/*! \file
 *! \brief Functions for accessing data stream statistics.
 */

/*! \brief Handle for a container carrying the data stream statistics.

    \details The statistics are collected by GigE Vision transport layer, as
    seen by GenTL producer on host (receiver) side of network.
   
    The statistics consist of some GigE Vision packet and block metrics counters,
    exposed by the SickGigEVisionTL GenTL producer implementation, hence the
    statistics might not be compatible with using other GenTL producer
    implementations.
   
    Please see the GigE Vision standard for a thorough explanation of the terms
    <i>packet</i> and <i>block</i>. Simply put a packet is a GigE Vision data
    stream UDP payload packet on the network between camera and connected
    receiver. A block consists of one or more packets, to build up an entire
    acquired camera data frame sent on the network. A GigE Vision block is also
    the content of a received buffer in the GenTL producer's acquisition engine.
   
    A simplified way to interpret the different statistics counters is that, for
    a healthy data stream, the counters should be in line with the following:
   
    <ol>
    <li>Counters \ref gsStatisticsSeenPacketCount and \ref gsStatisticsDeliveredPacketCount 
    should have the same value.</li>
   
    <li>Counters \ref gsStatisticsResendCommandCount and \ref gsStatisticsResendPacketCount 
    are ideally zero but can be non-zero, depending on conditions on the network.</li>
   
    <li>All other counters should be zero.</li>
    </ol> */
typedef struct GsStatisticsT* GsStatisticsH;

/*! \brief Queries number of overall packets seen. Any packets, including invalid and duplicate, seen by
     the GenTL producer acquisition engine.

    \param[in] statistics Data stream statistics object handle.
    \param[out] pErrorInfo Optional pointer to receive extended error info (see also \ref sec_error_handling).
    \return Current value of the queried statistics counter.
   */
GS_API int64_t gsStatisticsSeenPacketCount(GsStatisticsH statistics, GsErrorH* pErrorInfo);

/*! \brief Queries number of all packets missing, even after resend requests, in the delivered blocks.

    \param[in] statistics Data stream statistics object handle.
    \param[out] pErrorInfo Optional pointer to receive extended error info (see also \ref sec_error_handling).
    \return Current value of the queried statistics counter.
   */
GS_API int64_t gsStatisticsLostPacketCount(GsStatisticsH statistics, GsErrorH* pErrorInfo);

/*! \brief Queries total number of resend request commands, no matter if single or multi-packet ones.

    \param[in] statistics Data stream statistics object handle.
    \param[out] pErrorInfo Optional pointer to receive extended error info (see also \ref sec_error_handling).
    \return Current value of the queried statistics counter.
   */
GS_API int64_t gsStatisticsResendCommandCount(GsStatisticsH statistics, GsErrorH* pErrorInfo);

/*! \brief Queries number of packets requested to be resent.

    \param[in] statistics Data stream statistics object handle.
    \param[out] pErrorInfo Optional pointer to receive extended error info (see also \ref sec_error_handling).
    \return Current value of the queried statistics counter.
   */
GS_API int64_t gsStatisticsResendPacketCount(GsStatisticsH statistics, GsErrorH* pErrorInfo);

/*! \brief Queries number of all packets successfully received in all the delivered blocks.

    \param[in] statistics Data stream statistics object handle.
    \param[out] pErrorInfo Optional pointer to receive extended error info (see also \ref sec_error_handling).
    \return Current value of the queried statistics counter.
   */
GS_API int64_t gsStatisticsDeliveredPacketCount(GsStatisticsH statistics, GsErrorH* pErrorInfo);

/*! \brief Queries number of all packets explicitly announced as unavailable by the camera, possibly
    after resend request. 
   
    \details Possibly unavailable since no longer kept in memory in camera.

    \param[in] statistics Data stream statistics object handle.
    \param[out] pErrorInfo Optional pointer to receive extended error info (see also \ref sec_error_handling).
    \return Current value of the queried statistics counter.
   */
GS_API int64_t gsStatisticsUnavailablePacketCount(GsStatisticsH statistics, GsErrorH* pErrorInfo);

/*! \brief Queries number of blocks that were skipped somewhere. 

    \details Blocks for which no packet was seen. Can for instance happen if all packages in a block are lost on
     the network, or if camera for some speed-related reason needed to skip block.

    \param[in] statistics Data stream statistics object handle.
    \param[out] pErrorInfo Optional pointer to receive extended error info (see also \ref sec_error_handling).
    \return Current value of the queried statistics counter.
   */
GS_API int64_t gsStatisticsSkippedBlockCount(GsStatisticsH statistics, GsErrorH* pErrorInfo);

/*! \brief Queries number of incoming blocks that were discarded because no buffers were available when block arrived. 

    \details Possibly due to buffers not released back into the acquisition engine after previous use.

    \param[in] statistics Data stream statistics object handle.
    \param[out] pErrorInfo Optional pointer to receive extended error info (see also \ref sec_error_handling).
    \return Current value of the queried statistics counter.
   */
GS_API int64_t gsStatisticsEngineUnderrunCount(GsStatisticsH statistics, GsErrorH* pErrorInfo);

/*! \brief Queries number of blocks that were discarded in the receiving producer for some reason.

    \param[in] statistics Data stream statistics object handle.
    \param[out] pErrorInfo Optional pointer to receive extended error info (see also \ref sec_error_handling).
    \return Current value of the queried statistics counter.
   */
GS_API int64_t gsStatisticsDiscardedBlockCount(GsStatisticsH statistics, GsErrorH* pErrorInfo);

/*! \brief Queries number of blocks that were incomplete but still delivered.

    \param[in] statistics Data stream statistics object handle.
    \param[out] pErrorInfo Optional pointer to receive extended error info (see also \ref sec_error_handling).
    \return Current value of the queried statistics counter.
   */
GS_API int64_t gsStatisticsIncompleteBlockCount(GsStatisticsH statistics, GsErrorH* pErrorInfo);

/*! \brief Queries number of blocks that were detected as oversized, as in overflowing the
    buffer in acquisition engine.

    \param[in] statistics Data stream statistics object handle.
    \param[out] pErrorInfo Optional pointer to receive extended error info (see also \ref sec_error_handling).
    \return Current value of the queried statistics counter.
   */
GS_API int64_t gsStatisticsOversizedBlockCount(GsStatisticsH statistics, GsErrorH* pErrorInfo);

/*! \brief Releases the data stream statistics handle obtained from a previous API call.

    \details After this point, the handle is invalid and cannot be used in any subsequent API call.
    Using it is considered undefined behavior (and can lead to crash).
    See also \ref sec_api_handles.
    Same as with most handle-release calls, the return value and extended error info is provided
    for info purposes, although the application cannot do much with the problem if such function fails
    during the cleanup, except perhaps for logging such problem. See also \ref sec_error_handling.

    \param[in] statistics Handle to be released.
    \param[out] pErrorInfo Optional pointer to receive extended error info (see also \ref sec_error_handling).
    \return Success of the operation (see also \ref sec_error_handling).
    */
GS_API GsRet gsStatisticsRelease(GsStatisticsH statistics, GsErrorH* pErrorInfo);

#ifdef __cplusplus
} /* end of namespace gsc */
#endif

#endif /* GS_STATISTICS_H_INCLUDED */
