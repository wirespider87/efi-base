#include "stdafx.h"

CHAR8 * gEfiCallerBaseName = "";
UINT32 _gUefiDriverRevision = 0;

EFI_EXIT_BOOT_SERVICES exit_boot_services_original;
EFI_STATUS
EFIAPI
exit_boot_services_hook
(EFI_HANDLE image_handle, UINTN map_key)
{
    // before os boot code here

    return
        exit_boot_services_original
        (
            image_handle,
            map_key
        );
}

EFI_STATUS
EFIAPI
UefiMain
(EFI_HANDLE image_handle, EFI_SYSTEM_TABLE *system_table)
{
    EFI_STATUS status;
    EFI_EVENT wait_list;
    EFI_INPUT_KEY key;
    UINTN index;

    gST->ConOut->ClearScreen(gST->ConOut);
    gST->ConOut->SetAttribute(gST->ConOut, EFI_WHITE | EFI_BACKGROUND_BLACK);

    exit_boot_services_original = gBS->ExitBootServices;
    gBS->ExitBootServices = exit_boot_services_hook;

    Print(L"unplug USB\npress anything key to continue . . .");

    do
    {
        wait_list = gST->ConIn->WaitForKey;
        status = gBS->WaitForEvent(1, &wait_list, &index);
        gST->ConIn->ReadKeyStroke(gST->ConIn, &key);

        Print(L"\n");
        if (usb_device_exists()) Print(L"unplug USB\npress anything key to continue . . .");
        else break;
    }
    while (key.ScanCode != SCAN_F11); // if F11 is pressed it will boot even with USB

    Print(L"[+] USB unplugged.\n");
    gBS->Stall(stm(2));

    status = launch_windows_boot_manager();
    if (EFI_ERROR(status))
    {
        Print(L"[-] launching windows boot manager failed, does windows exist?.\n");
        gBS->Stall(stm(3));
    }

    return EFI_SUCCESS;
}

EFI_STATUS
EFIAPI
uefi_unload
(EFI_HANDLE image_handle)
{
    return EFI_SUCCESS;
}

EFI_STATUS
EFIAPI
UefiUnload
(EFI_HANDLE imageHandle)
{
    return EFI_SUCCESS;
}
