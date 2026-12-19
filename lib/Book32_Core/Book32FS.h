#pragma once
#include <LittleFS.h>
#include <FS.h>

// =============================================================================
// Offline eReader storage
// =============================================================================
// The eReader mounts an external FAT32 microSD card at /ebooks when available.
// This makes the physical card root appear as EbookFS.open("/") and as POSIX
// paths under /ebooks for the EPUB unzip/decoder code. A dedicated internal
// LittleFS partition named "ebooks" is retained as a fallback.
// SystemFS is the small internal LittleFS partition named "spiffs".
// =============================================================================

// System Filesystem - uses the default LittleFS singleton
// Mounted at /littlefs, partition label "spiffs"
#define SystemFS LittleFS

// Ebook storage points to the external microSD card when mounted, or to
// the internal LittleFS fallback. Both expose the same /ebooks path to the reader.
extern fs::FS* EbookFSPtr;
#define EbookFS (*EbookFSPtr)

bool mountBook32Storage();
bool beginEbookStorage(bool internalPartitionBlank);
uint64_t ebookStorageTotalBytes();
uint64_t ebookStorageUsedBytes();
bool ebookStorageUsesSD();
void endEbookStorageForSleep();
