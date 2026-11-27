/* CoA64: stands in for xvidcore where its prebuilt library is absent; every call fails, so no video decodes. */
#include <xvid.h>

int xvid_global(void* handle, int opt, void* param1, void* param2) {
    (void)handle; (void)opt; (void)param1; (void)param2;
    return XVID_ERR_FAIL;
}

int xvid_decore(void* handle, int opt, void* param1, void* param2) {
    (void)handle; (void)opt; (void)param1; (void)param2;
    return XVID_ERR_FAIL;
}
