#include "Book32FS.h"
#include <Arduino.h>
#include "Config.h"
#include <esp_partition.h>
#include <SPI.h>
#include <SD.h>

static fs::LittleFSFS internalEbookFS;
fs::FS* EbookFSPtr = &internalEbookFS;
static bool usingSD = false;

// Check the dedicated internal ebook partition before allowing LittleFS to
// format it. This keeps existing internal books safe if the SD card is absent.
static bool partitionLooksBlank(const char* label) {
    const esp_partition_t* partition = esp_partition_find_first(
        ESP_PARTITION_TYPE_DATA, ESP_PARTITION_SUBTYPE_ANY, label);
    if (!partition) return false;

    uint8_t buffer[256];
    const size_t bytesToCheck = min((size_t)4096, (size_t)partition->size);
    for (size_t offset = 0; offset < bytesToCheck; offset += sizeof(buffer)) {
        const size_t amount = min(sizeof(buffer), bytesToCheck - offset);
        if (esp_partition_read(partition, offset, buffer, amount) != ESP_OK) return false;
        for (size_t i = 0; i < amount; ++i) if (buffer[i] != 0xFF) return false;
    }
    return true;
}

bool beginEbookStorage(bool internalPartitionBlank) {
#if BOOK32_HAS_SD
    // Both SPI devices share clock and MOSI. Each has a dedicated CS, and the
    // SD adapter additionally uses MISO. DisplayMgr initializes SPI with
    // these shared pins before this function is called.
    pinMode(EPD_CS, OUTPUT);
    digitalWrite(EPD_CS, HIGH);
    pinMode(SD_CS, OUTPUT);
    digitalWrite(SD_CS, HIGH);
    delay(10);

    if (SD.begin(SD_CS, SPI, 4000000, "/ebooks", 10, false)) {
        EbookFSPtr = &SD;
        usingSD = true;
        Serial.printf("Ebook storage: MicroSD (%llu MB)\n",
                      SD.cardSize() / (1024ULL * 1024ULL));
        return true;
    }
    Serial.println("Ebook storage: no MicroSD mounted; using internal flash fallback");
#endif

    EbookFSPtr = &internalEbookFS;
    usingSD = false;
    bool mounted = internalEbookFS.begin(false, "/ebooks", 10, "ebooks");
    if (!mounted && internalPartitionBlank) {
        Serial.println("EbookFS is blank; formatting first-use internal ebook storage...");
        mounted = internalEbookFS.begin(true, "/ebooks", 10, "ebooks");
    }
    return mounted;
}

bool mountBook32Storage() {
    const bool systemOK = SystemFS.begin(true, "/littlefs", 10, "spiffs");
    if (systemOK) Serial.printf("SystemFS mounted (%u / %u bytes)\n",
                                SystemFS.usedBytes(), SystemFS.totalBytes());
    else Serial.println("Warning: SystemFS could not be mounted");

    const bool blank = partitionLooksBlank("ebooks");
    const bool ebooksOK = beginEbookStorage(blank);
    Serial.printf("Ebook storage %s (%s)\n", ebooksOK ? "ready" : "failed",
                  ebookStorageUsesSD() ? "MicroSD root" : "internal LittleFS fallback");
    return ebooksOK;
}

uint64_t ebookStorageTotalBytes() {
#if BOOK32_HAS_SD
    if (usingSD) return SD.totalBytes();
#endif
    return internalEbookFS.totalBytes();
}

uint64_t ebookStorageUsedBytes() {
#if BOOK32_HAS_SD
    if (usingSD) return SD.usedBytes();
#endif
    return internalEbookFS.usedBytes();
}

bool ebookStorageUsesSD() { return usingSD; }

void endEbookStorageForSleep() {
#if BOOK32_HAS_SD
    if (usingSD) SD.end();
#endif
}
