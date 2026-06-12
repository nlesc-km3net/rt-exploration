/*
 * The code is missing all error checking.
 *
 * Heavily inspired by the examples in https://github.com/GPUOpen-LibrariesAndSDKs/HIPRTSDK
 *
 */

#include <hip/hip_runtime.hpp>
#include <hiprt/hiprt.h>

int main(int argc, char* argv[]) {
    hipCtx_t context;
    hipDevice_t device;
    hiprtContextCreationInput rtCtxInput;
    hiprtContext rtContext;

    // Create HIP context (even if deprecated)
    hipInit(0);
    hipGetDevice(&device);
    hipCtxCreate(&context, 0, device);

    // Create HIPRT context
    rtCtxInput.ctxt = context;
    rtCtxInput.deviceType = hiprtDeviceAMD;
    rtCtxInput.device = device;
    hiprtCreateContext(HIPRT_API_VERSION, rtCtxInput, rtContext);

    // Delete contexts
    hiprtDestroyContext(rtContext);
    hipCtxDestroy(context);

    return 0;
}
