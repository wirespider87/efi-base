#pragma once

#include <Uefi.h>
#include <Library/UefiLib.h>
#include <Library/DebugLib.h>
#include <Library/MemoryAllocationLib.h>
#include <Library/UefiBootServicesTableLib.h>
#include <Library/UefiRuntimeServicesTableLib.h>
#include <Library/DevicePathLib.h>
#include <Library/PrintLib.h>
#include <Library/FileHandleLib.h>
#include <Protocol/SimpleFileSystem.h>
#include <Protocol/LoadedImage.h>
#include <IndustryStandard/PeImage.h>
#include <Guid/GlobalVariable.h>
#include <Guid/FileInfo.h>
#include "src/util/util.h"
#include "src/usb/usb_detect.h"
#include "src/boot/boot_manager.h"

typedef EFI_STATUS
(
    EFIAPI *EFI_EXIT_BOOT_SERVICES
)
(
    IN EFI_HANDLE image_handle,
    IN UINTN map_key
);

extern EFI_EXIT_BOOT_SERVICES exit_boot_services_original;
