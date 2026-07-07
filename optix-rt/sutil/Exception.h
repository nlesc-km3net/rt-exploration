#pragma once

#include <cuda_runtime.h>
#include <iostream>
#include <sstream>

#define OPTIX_CHECK( call )                                                    \
    ::optixCheck( call, #call, __FILE__, __LINE__ )

#define OPTIX_CHECK_LOG( call )                                                \
    do                                                                         \
    {                                                                          \
        char   LOG[2048];                                                      \
        size_t LOG_SIZE = sizeof( LOG );                                       \
        ::optixCheckLog( call, LOG, sizeof( LOG ), LOG_SIZE, #call,     \
                                __FILE__, __LINE__ );                          \
    } while( false )

#define CUDA_CHECK( call ) ::cudaCheck( call, #call, __FILE__, __LINE__ )
#define CUDA_SYNC_CHECK() ::cudaSyncCheck(__FILE__, __LINE__)

inline void optixCheck( OptixResult res, const char* call, const char* file, unsigned int line ) noexcept
{
    if( res != OPTIX_SUCCESS )
    {
        try
        {
            std::cerr << "Optix call '" << call << "' failed: " << file << ':'
                      << line << ")\n";
        }
        catch( ... )
        {
        }
        std::terminate();
    }
}

inline void optixCheckLog( OptixResult  res,
                           const char*  log,
                           size_t       sizeof_log,
                           size_t       sizeof_log_returned,
                           const char*  call,
                           const char*  file,
                           unsigned int line )
{
    if( res != OPTIX_SUCCESS )
    {
        std::cerr << "Optix call '" << call << "' failed: " << file << ':' << line << ")\nLog:\n"
           << log << ( sizeof_log_returned > sizeof_log ? "<TRUNCATED>" : "" ) << '\n';
        std::terminate();
    }
}


inline void cudaCheck( cudaError_t error, const char* call, const char* file, unsigned int line )
{
    if( error != cudaSuccess )
    {
        std::stringstream ss;
        std::cerr << "CUDA call (" << call << " ) failed with error: '"
           << cudaGetErrorString( error ) << "' (" << file << ":" << line << ")\n";
        std::terminate();
    }
}

inline void cudaSyncCheck( const char* file, unsigned int line )
{
    cudaDeviceSynchronize();
    cudaError_t error = cudaGetLastError();
    if( error != cudaSuccess )
    {
        std::stringstream ss;
        std::cerr << "CUDA error on synchronize with error '"
           << cudaGetErrorString( error ) << "' (" << file << ":" << line << ")\n";
        std::terminate();
    }
}
