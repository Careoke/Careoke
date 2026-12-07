#ifndef PARSER_H
#define PARSER_H

#define FILE_SIGNATURE "[gameliboke]"
#define ZERO "=0="
#define TMPF "tmp.liboke"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// default liboke
static const char DEFAULT_LIBOKE[] =
    "[gameliboke]\n"
    "\n"
    "[settings] \\0\\\n"
    "        master_sound - 100\n"
    "        background_sound - 100\n"
    "        background_color - =0=\n"
    "        default_config - =0=\n"
    "        auto_save - 0\n"
    "\\1\\\n"
    "[cards] \\0\\\n"
    "\\1\\"
    "\n"
    "[DONE]\n";

/**
 * @breif a struct that holds the settings values from liboke
 *
 * @var master_sound Floating volume value of all kind of music that running
 *
 * @var background_sound Floating volume of background music(at the start up)
 *
 * @var background_color hexdecial value for color of the theme
 *
 * @var default_config where the default config(liboke) is
 *
 * @var auto_save should the cards be automaticlly imported?
 */
typedef struct Settings
{
    float master_sound;
    float background_sound;
    unsigned int background_color;
    char *default_config;
    int auto_save;
} Settings;

/**
 * @brief a struct that holds one value of card from liboke
 *
 * @var name title of the card
 *
 * @var length the music lenght of the music track in secconds
 *
 * @var score the last played score of the game for that card
 *
 * @var musicPath the directory of the intrumental music
 *
 * @var lrcPath the directory of the LRC
 *
 * @var songPath (optional) the directory of the vocal + intrumental music
 */
typedef struct
{
    char *name;
    float length;
    float score;
    char *musicPath;
    char *lrcPath;
    char *songPath;
} MusicTrack;

/**
 * @brief Deck a bunch of card
 *
 * @var card a array of cards
 *
 * @var count the number of cards
 */
typedef struct Deck
{
    MusicTrack *card;
    int count;
} Deck;

/**
 * @brief a enum the holds the type of editable parameter we have in settings
 *
 * @var SETTING_MASTER_SOUND or master_sound
 *
 * @var SETTING_BACKGROUND_SOUND or background_sound
 *
 * @var SETTING_BACKGROUND_COLOR or background_color
 *
 * @var SETTING_DEFAULT_CONFIG or default_config
 */
typedef enum SettingType
{
    SETTING_MASTER_SOUND = 0,
    SETTING_BACKGROUND_SOUND,
    SETTING_BACKGROUND_COLOR,
    SETTING_DEFAULT_CONFIG,
    SETTING_AUTO_SAVE,
} SettingType;

/**
 * @brief a enum the holds the type of editable parameter we have in a single card/MusicTrack
 *
 * @var CARD_TITLE or name
 *
 * @var CARD_LENGTH or length
 *
 * @var CARD_SCORE or score
 *
 * @var CARD_VOCAL_PATH or musicPath
 *
 * @var CARD_MP3_PATH or lrcPath
 *
 * @var CARD_LRC_PATH or songPath
 */
typedef enum Cardtype
{
    CARD_TITLE = 0,
    CARD_LENGTH,
    CARD_SCORE,
    CARD_VOCAL_PATH,
    CARD_MP3_PATH,
    CARD_LRC_PATH,
} Cardtype;

/**
 * @brief Read a File (as text) from a file stream
 *
 * @var f file stream to read
 *
 * @var spacing wether it should return a string that has spacings/ /n / /0 in it
 *
 * @returns Returns the null terminated string buffer from the file stream
 */
char *ReadFileStream(FILE *f, int spacing);

/**
 * @brief Free a signle card
 *
 * @var card the MusicTrack to free
 *
 */
void freeCard(MusicTrack card);

/**
 * @brief Free every card in a deck
 *
 * @var deck the deck to free
 *
 */
void freeDeck(Deck deck);

/**
 * @brief Free a all variable in settings
 *
 * @var sets sets of settings to free
 *
 */
void freeSettings(Settings sets);

/**
 * @brief Free every deck and settings values
 *
 * @var deck the deck to free
 *
 * @var sets sets of setting to free
 *
 */
void freeLiboke(Deck deck, Settings sets);

/**
 * @brief checks if the .liboke file is valid
 *
 * @var dir directory of the liboke file
 *
 * @returns Return 0 if valid, if not return 1
 */
int ValidateOke(const char *dir);

/**
 * @brief Reads the liboke file and fill the value
 *
 * @var dir directory of the liboke file
 *
 * @var cards Deck of cards to fill
 *
 * @var sets sets of setting to fill
 *
 * @returns Returns 1 if anything goes wrong
 *
 */
int ReadOKEData(const char *dir, Deck *cards, Settings *sets);

/**
 * @brief change or set a specific value in the sets of settings
 *
 * @warning Indir can't be same as Outdir & need to call ReadOKEData() again to fill it in deck
 *
 * @var InDir the config file to change
 *
 * @var Outdir the temporary file where the value will be change and later get deleted
 *
 * @var type settings type to change
 *
 * @var val the value to replace it
 *
 * @returns Returns 1 if anything goes wrong
 *
 */
int SetSettingDataEx(const char *Indir, const char *Outdir, SettingType type, const char *val);

/**
 * @brief change or set a specific value in a specifc index of card
 *
 * @warning Indir can't be same as Outdir & need to call ReadOKEData() again to fill it in deck
 *
 * @var InDir the config file to change
 *
 * @var Outdir the temporary file where the value will be change and later get deleted
 *
 * @var type settings type to change
 *
 * @var cardIndex the index of card to change
 *
 * @var val the value to replace it
 *
 * @returns Returns 1 if anything goes wrong
 *
 */
int SetCardDataEx(const char *Indir, const char *Outdir, Cardtype type, int cardIndex, const char *val);

/**
 * @brief Add a new card to the card list
 *
 * @warning Indir can't be same as Outdir & need to call ReadOKEData() again to fill it in deck
 *
 * @var InDir the config file to change
 *
 * @var Outdir the temporary file where the value will be change and later get deleted
 *
 * @var NewCard the card to add
 *
 * @returns Returns 1 if anything goes wrong
 *
 */
int AddNewCardEx(const char *Indir, const char *Outdir, MusicTrack NewCard);

/**
 * @brief Add a new card to the card list
 *
 * @warning Indir can't be same as Outdir & need to call ReadOKEData() again to fill it in deck
 *
 * @var InDir the config file to change
 *
 * @var Outdir the temporary file where the value will be change and later get deleted
 *
 * @var cardIndex the index of card to delete
 *
 * @returns Returns 1 if anything goes wrong
 *
 */
int RemoveCardEx(const char *Indir, const char *Outdir, int cardIndex);

/**
 * @brief simpler SetSettingDataEx()
 *
 * @warning liboke need to be in the same dir as the library
 *
 * @var dir the config file to change
 *
 * @var type the type of setting to change
 *
 * @var val the desired value
 *
 * @returns Returns 1 if anything goes wrong
 *
 */
int SetSettingData(const char *dir, SettingType type, char *val);

/**
 * @brief change or set a specific value in a specifc index of card
 *
 * @warning liboke need to be in the same dir as the library
 *
 * @var dir the config file to change
 *
 * @var type settings type to change
 *
 * @var cardIndex the index of card to change
 *
 * @var val the value to replace it
 *
 * @returns Returns 1 if anything goes wrong
 *
 */
int SetCardData(const char *dir, Cardtype type, int cardIndex, char *val);

/**
 * @brief Add a new card to the card list
 *
 * @warning liboke need to be in the same dir as the library
 *
 * @var dir the config file to change
 *
 * @var NewCard the card to add
 *
 * @returns Returns 1 if anything goes wrong
 *
 */
int AddNewCard(const char *dir, MusicTrack NewCard);

/**
 * @brief Add a new card to the card list
 *
 * @warning liboke need to be in the same dir as the library
 *
 * @var dir the config file to change
 *
 * @var cardIndex the index of card to delete
 *
 * @returns Returns 1 if anything goes wrong
 *
 */
int RemoveCard(const char *dir, int cardIndex);

/**
 * @brief Reset the file into the default liboke
 *
 * @var dir direcotry of the config file to rest
 *
 * @returns Returns 1 if anything goes wrong
 */
int ResetLiboke(const char *dir);

/**
 * @brief Export the liboke to a output file
 *
 * @var inDir the input file
 *
 * @var outDir the output file
 *
 * @var comments 1 if you want comments 0 if you don't want
 *
 * @returns Returns 1 if anything goes wrong
 */
int ExportLiboke(const char *inDir, const char *outDir, int comments);

#endif // !PARSER_H