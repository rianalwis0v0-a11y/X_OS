#ifndef TITAN_TKEF_MANAGER_H
#define TITAN_TKEF_MANAGER_H
#include "../../abi/tkef.h"
int tkef_init(void);
int tkef_register_extension(const tkef_extension_descriptor_t *descriptor, tkef_handle_t *handle_out);
int tkef_unregister_extension(tkef_handle_t handle);
int tkef_register_export(tkef_handle_t owner, const char *name, void *address, u32 version, u32 flags);
int tkef_export_acquire(tkef_handle_t requester, const char *name, u32 minimum_version, tkef_export_ref_t *reference);
void tkef_export_release(tkef_export_ref_t *reference);
int tkef_register_service(tkef_handle_t owner, const char *name, tkef_service_fn callback);
int tkef_call_service(tkef_handle_t requester, const char *name, u64 arg1, u64 arg2, u64 arg3, i64 *result_out);
#endif
