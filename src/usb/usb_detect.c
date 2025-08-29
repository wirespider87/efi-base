#include <Library/UefiLib.h>
#include <Library/UefiBootServicesTableLib.h>
#include <Protocol/SimpleFileSystem.h>
#include <Guid/FileInfo.h>
#include "usb_detect.h"

static 
UINT64 
get_info_size
(EFI_FILE *file)
{
    UINTN info_size = 0;
    if (file->GetInfo(file, &gEfiFileInfoGuid, &info_size, NULL) != EFI_BUFFER_TOO_SMALL) return 1;

    return (UINT64)info_size;
}

static 
unsigned 
int 
get_info
(EFI_FILE *file, EFI_FILE_INFO *info, UINT64 size)
{
    return (size > 1) && (file->GetInfo(file, &gEfiFileInfoGuid, (UINTN *)&size, info) == EFI_SUCCESS);
}

unsigned 
int 
usb_device_exists
(void)
{
    EFI_BOOT_SERVICES *bs = gBS;
    EFI_GUID sfsp_guid = EFI_SIMPLE_FILE_SYSTEM_PROTOCOL_GUID;
    EFI_HANDLE *handles = NULL;
    UINTN handle_count = 0;
    EFI_STATUS status;
    EFI_FILE_PROTOCOL *file = NULL;
    EFI_FILE_PROTOCOL *root = NULL;
    BOOLEAN found = FALSE;

    status = bs->LocateHandleBuffer(ByProtocol, &sfsp_guid, NULL, &handle_count, &handles);

    if (EFI_ERROR(status)) return 0;

    for (int index = 0; index < (int)handle_count; index++)
    {
        EFI_SIMPLE_FILE_SYSTEM_PROTOCOL *fs = NULL;

        status = bs->HandleProtocol(handles[index], &sfsp_guid, (void **)&fs);
        if (EFI_ERROR(status)) continue;

        status = fs->OpenVolume(fs, &root);
        if (EFI_ERROR(status)) continue;

        // you can call root->Open here and do file operations on USB all is setup

        if (!EFI_ERROR(status)) { found = TRUE; break; }
        if (root != NULL) { root->Close(root); root = NULL; }
    }

    if (file != NULL) file->Close(file);
    if (root != NULL) root->Close(root);

    return found ? 1 : 0;
}
