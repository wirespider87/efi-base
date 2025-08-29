#include <Library/UefiLib.h>
#include <Library/UefiBootServicesTableLib.h>
#include <Library/DevicePathLib.h>
#include <Protocol/SimpleFileSystem.h>
#include "boot_manager.h"
#include "../util/util.h"

EFI_STATUS
launch_windows_boot_manager(void)
{
    EFI_STATUS status;
    EFI_HANDLE *handle_buffer = NULL;
    UINTN handle_count = 0;
    EFI_DEVICE_PATH_PROTOCOL *device_path = NULL;
    EFI_HANDLE image_handle = NULL;

    status = gBS->LocateHandleBuffer
    (
        ByProtocol,
        &gEfiSimpleFileSystemProtocolGuid,
        NULL,
        &handle_count,
        &handle_buffer
    );

    if (EFI_ERROR(status)) return status;

    for (UINTN i = 0; i < handle_count; i++)
    {
        EFI_SIMPLE_FILE_SYSTEM_PROTOCOL *file_system = NULL;
        EFI_FILE_PROTOCOL *root = NULL;
        EFI_FILE_PROTOCOL *boot_mgr = NULL;

        status = gBS->HandleProtocol
        (
            handle_buffer[i],
            &gEfiSimpleFileSystemProtocolGuid,
            (VOID **)&file_system
        );

        if (EFI_ERROR(status)) continue;

        status = file_system->OpenVolume(file_system, &root);
        if (EFI_ERROR(status)) continue;

        status = root->Open
        (
            root,
            &boot_mgr,
            L"\\EFI\\Microsoft\\Boot\\bootmgfw.efi",
            EFI_FILE_MODE_READ, 0
        );

        if (!EFI_ERROR(status))
        {
            boot_mgr->Close(boot_mgr);
            root->Close(root);

            CHAR16 *file_path = L"\\EFI\\Microsoft\\Boot\\bootmgfw.efi";
            device_path = FileDevicePath(handle_buffer[i], file_path);
            if (device_path == NULL) continue;

            status = gBS->LoadImage(FALSE, gImageHandle, device_path, NULL, 0, &image_handle);
            if (EFI_ERROR(status)) continue;
            gBS->Stall(stm(1));

            status = gBS->StartImage(image_handle, NULL, NULL);
            if (EFI_ERROR(status))
            {
                Print(L"starting windows boot manager failed: %r\n", status);
                gBS->UnloadImage(image_handle);
            }

            if (handle_buffer != NULL) gBS->FreePool(handle_buffer);

            return status;
        }

        root->Close(root);
    }

    if (handle_buffer != NULL) gBS->FreePool(handle_buffer);

    Print(L"windows boot manager not found.\nis windows installed on this machine?\n");
    return EFI_NOT_FOUND;
}
