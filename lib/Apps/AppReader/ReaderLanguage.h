#pragma once
#include <Arduino.h>

// Editable on-device UI translations. Change the Dutch strings in the NL
// table to your preferred wording; the English table is the fallback.
namespace ReaderLanguage {
enum Language : uint8_t { ENGLISH = 0, DUTCH = 1 };
enum Text : uint8_t {
    LIBRARY_TITLE, BOOK_SINGULAR, BOOK_PLURAL, EMPTY_LIBRARY, EMPTY_LIBRARY_HINT,
    SETTINGS_TITLE, LANGUAGE_LABEL, ENGLISH_LABEL, DUTCH_LABEL,
    ORIENTATION_LABEL, LANDSCAPE_LABEL, LANDSCAPE_180_LABEL,
    FONT_FAMILY_LABEL, OPEN_SANS_LABEL, FREESANS_LABEL, FONT_SIZE_LABEL,
    SLEEP_TIMEOUT_LABEL, SLEEP_OFF_LABEL, SLEEP_1_MINUTE, SLEEP_5_MINUTES,
    SLEEP_10_MINUTES, SLEEP_15_MINUTES, SLEEP_30_MINUTES, SLEEP_60_MINUTES,
    BACK_TO_LIBRARY, SELECT_TO_CHANGE, PREVIOUS_NEXT_HINT,
    READING_SETTINGS, CHAPTER_LABEL, PAGE_LABEL,
    OPENING_BOOK, LOADING_BOOKS, LOADING_COVERS, ERROR_NO_BOOKS,
    TEXT_PREVIEW, TEXT_SIZE, PAGE_TURN, REFRESH_FREQUENCY,
    INDEXING_CHAPTERS, LOADING_CONTENT, RESTORING_PAGE, LAYING_OUT_PAGE, LIBRARY_BUTTON_HINT, WAKE_MESSAGE,
    LIBRARY_BUTTON_HINT2, SETTINGS_HINT2,
    TEXT_COUNT
};

inline const char* get(Language language, Text key) {
    static const char* const EN[TEXT_COUNT] = {
        "My Library", "book", "books", "Your library is empty",
        "Put .epub files in the SD card root.",
        "Settings", "Language", "English", "Nederlands",
        "Screen orientation", "Portrait", "Portrait 180 degrees",
        "Font family", "Open Sans", "FreeSans", "Font size",
        "Sleep timeout", "Off", "1 minute", "5 minutes", "10 minutes",
        "15 minutes", "30 minutes", "60 minutes", "Back to library",
        "Hold MENU to change", "PLUS/MINUS: move   Hold PLUS: change",
        "Reading settings", "Chapter", "Page", "Opening book...",
        "Finding books...", "Loading book covers...", "No EPUB books found",
        "Text preview", "Text size", "Page turn", "Full refresh",
        "Indexing chapters...", "Loading book content...", "Restoring your page...", "Laying out first page...",
        "PLUS: next   Hold PLUS: open   MINUS: previous", "Press a button to wake up",
        "MENU: bookshelf   Hold MENU: settings", "MENU: back to library"
    };
    static const char* const NL[TEXT_COUNT] = {
        "Mijn bibliotheek", "boek", "boeken", "Je bibliotheek is leeg",
        "Plaats .epub-bestanden in de hoofdmap van de SD-kaart.",
        "Instellingen", "Taal", "English", "Nederlands",
        "Schermstand", "Staand", "Staand 180 graden",
        "Lettertype", "Open Sans", "FreeSans", "Lettergrootte",
        "Slaaptimer", "Uit", "1 minuut", "5 minuten", "10 minuten",
        "15 minuten", "30 minuten", "60 minuten", "Terug naar bibliotheek",
        "Houd PLUS ingedrukt om te wijzigen", "PLUS/MIN: selecteren   PLUS lang ingedrukt: wijzigen",
        "Leesinstellingen", "Hoofdstuk", "Pagina", "Boek openen...",
        "Boeken zoeken...", "Boekomslagen laden...", "Geen EPUB-boeken gevonden",
        "Tekstvoorbeeld", "Tekstgrootte", "Pagina omslaan", "Volledig verversen",
        "Hoofdstukken indexeren...", "Boekinhoud laden...", "Vorige pagina herstellen...", "Eerste pagina opmaken...",
        "PLUS kort: volgende   PLUS lang: openen   MIN: vorige", "Druk op een knop om te ontwaken",
        "MENU kort: boekenplank   MENU lang: instellingen", "MENU: terug naar bibliotheek"
    };
    const uint8_t index = static_cast<uint8_t>(key);
    if (index >= TEXT_COUNT) return "";
    return language == DUTCH ? NL[index] : EN[index];
}
} // namespace ReaderLanguage
