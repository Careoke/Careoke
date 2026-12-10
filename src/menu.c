#include "../headers/menu.h"
#include "../headers/utility.h"
#include "../headers/tinyfiledialogs.h"

Rectangle play = {0, 0, 400, 75};
Rectangle setting = {0, 0, 400, 75};
Rectangle credit = {0, 0, 400, 75};
Rectangle Exit = {0, 0, 400, 75};
Rectangle close = {0, 0, 50, 50};
Rectangle Discard1 = {0};
Rectangle Discard2 = {0};
Rectangle DropB1 = {0, 0, 0, 0};
Rectangle DropB2 = {0, 0, 0, 0};
Rectangle UrlBox = {0, 0, 0, 0};
Rectangle Subwindow = {0};
Rectangle ExitWindow = {0};
Rectangle ExitButton1 = {0};
Rectangle ExitButton2 = {0};
Rectangle ButContinue = {0};
Rectangle Rlocal = {0};
Rectangle Rlibrary = {0};
Rectangle RbgLoc = {0};

Card raylib = {0};
Card libtinyfiledialogs = {0};
Card Colorhunt = {0};
Card j1gggs = {0};

Color ColCont = {18, 84, 79, 255};
Color Rhcolor = {206, 206, 189, 255};
Color Rlcolor = {106, 121, 93, 255};

Image tmp_tRay = {0};
Image tmp_tLibtinyfiledialogs = {0};
Image tmp_tColorhunt = {0};
Image tmp_tJ1gggs = {0};

Texture2D tRay = {0};
Texture2D tLibtinyfiledialogs = {0};
Texture2D tColorhunt = {0};
Texture2D tJ1gggs = {0};

enum OPT option = NONE;
enum STATE mode = NOT;
enum SCREENIN scrin = LOCAL;

bool isWindowFocus = false;
int errTime;
char *filePaths[MAX_FILEPATH_RECORDED] = {0};
int filePathCounter = 0;
char *tmpMp3Path = NULL;
char *tmpLrcPath = NULL;
const char *filters[] = {"*.mp3", "*.lrc"};
bool enter = false;
bool showExit = false;
bool DropBoxHovered = 0;
bool showContinue = 0;
bool ShowSave = false;
bool ticked = false;
bool ShoweditMenu = false;

bool isMp3 = 0;
bool isLrc = 0;
int inMp3 = -1;
int inLrc = -1;
int Image_seal = 0;
int scrollOffset = 0;

/*
EXPLANANTION:

1.Why DropB1.width = (GetScreenWidth() - 180) / 2;;
    so the Drop Box will have a 60px padding from both side of the window bcz of that 2 Box will look like this
    |----------------------|
    |60|--x--|60|--x--| 60|      so if we do the math
    |60|--x--|60|--x--| 60|      60 + x + 60 + x + 60 = GetScreenWidth()
    |---------------------|         and so the x = (GetScreenWidth() - 180) / 2
    <--GetScreenWidth()-->
*/

void idk()
{
    // i don't know
}

void InitImages()
{
    ImageResize(
        &tmp_tRay,
        (int)MeasureTextHeight(raylib.Head, 30),
        (int)MeasureTextHeight(raylib.Head, 30));

    ImageResize(
        &tmp_tLibtinyfiledialogs,
        (int)MeasureTextHeight(libtinyfiledialogs.Head, 30),
        (int)MeasureTextHeight(libtinyfiledialogs.Head, 30));

    ImageResize(
        &tmp_tColorhunt,
        (int)MeasureTextHeight(Colorhunt.Head, 30),
        (int)MeasureTextHeight(Colorhunt.Head, 30));

    ImageResize(
        &tmp_tJ1gggs,
        (int)MeasureTextHeight(j1gggs.Head, 30),
        (int)MeasureTextHeight(j1gggs.Head, 30));

    tRay = LoadTextureFromImage(tmp_tRay);
    tLibtinyfiledialogs = LoadTextureFromImage(tmp_tLibtinyfiledialogs);
    tColorhunt = LoadTextureFromImage(tmp_tColorhunt);
    tJ1gggs = LoadTextureFromImage(tmp_tJ1gggs);

    UnloadImage(tmp_tJ1gggs);
    UnloadImage(tmp_tColorhunt);
    UnloadImage(tmp_tLibtinyfiledialogs);
    UnloadImage(tmp_tRay);
    Image_seal = 1;
}

void UnloadTimages()
{
    UnloadTexture(tColorhunt);
    UnloadTexture(tRay);
    UnloadTexture(tLibtinyfiledialogs);
    UnloadTexture(tJ1gggs);
}

Nex DrawLibCard(int maxCardX, int maxCardY, float maxCardW, int Y, MusicTrack card, int index)
{
    int margin = 50;
    int CradWidth = maxCardW - margin * 2;
    int CardHeight = MeasureTextHeight(TextFormat("%s\n%ds | Last Score: %d%%", card.name, card.length, card.score), 40) + 40 * 2;
    int cardX = maxCardX + margin;
    int cardY = maxCardY + Y + margin;
    int playWidth = 50;
    int playHeight = 60;
    static int hoveredIndex = -1;
    static int hoveredIndex2 = -1;
    static float playAnim = 0.0f;
    static float thcikAnim = 0.0f;
    static float alphaAnim = 0.0f;
    static int target_index = -1;
    float maxAnim = playWidth * 2.0f;

    Rectangle bufRec = {
        .x = cardX,
        .y = cardY,
        .width = CradWidth,
        .height = CardHeight};

    DrawRectangleRec(bufRec, (Color){221, 211, 154, 255});
    DrawText(GetFileNameWithoutExt(card.name), cardX + maxAnim + margin, cardY + 25, 50, BLACK);
    DrawText(TextFormat("%02d:%02d | Last Score: %d%%", (int)card.length / 60, (int)card.length % 60, card.score), cardX + maxAnim + margin, cardY + 100, 30, BLACK);

    float dotX = bufRec.x + bufRec.width - 30;
    float dotY = bufRec.y + bufRec.height / 2;
    DrawCircle(
        dotX,
        dotY,
        5,
        BLACK);
    DrawCircle(
        dotX,
        dotY + 15,
        5,
        BLACK);
    DrawCircle(
        dotX,
        dotY - 15,
        5,
        BLACK);
    Rectangle eBoundbox = {
        .x = dotX - 15,
        .y = bufRec.y,
        .width = bufRec.x + bufRec.width - (dotX - 15),
        .height = bufRec.height};

    if (hoverButton(eBoundbox))
    {
        if (!ShoweditMenu)
        {
            if (hoveredIndex2 != index)
            {
                hoveredIndex2 = index;
                alphaAnim = 0.0f;
            }
            alphaAnim += 300.0f * GetFrameTime();
        }
        if (isMouseClicked())
        {
            ShoweditMenu = !ShoweditMenu;
            if (ShoweditMenu)
                target_index = index;
            else
                target_index = -1;
        }
    }
    else if (hoveredIndex2 == index)
    {
        alphaAnim -= 300.0f * GetFrameTime();
    }
    if (hoveredIndex2 == index)
    {
        if (alphaAnim > 100.0f)
            alphaAnim = 100.0f;
        if (alphaAnim < 0.0f)
            alphaAnim = 0.0f;
        DrawRectangleRec(eBoundbox, (Color){0, 0, 0, (unsigned char)alphaAnim});
    }

    if (ShoweditMenu)
    {
        if (IsKeyPressed(KEY_ESCAPE))
        {
            target_index = -1;
            ShoweditMenu = false;
        }
        DrawRectangle(0, 0, GetScreenWidth(), GetScreenHeight(), (Color){255, 255, 255, 255 / 7});

        Rectangle Edoptions[3];
        Edoptions[0].width = Edoptions[1].width = Edoptions[2].width = GetScreenWidth() * 0.65f;
        Edoptions[0].height = Edoptions[1].height = Edoptions[2].height = 100;
        Edoptions[0].x = Edoptions[1].x = Edoptions[2].x = GetScreenWidth() / 2 - Edoptions[0].width / 2;
        Edoptions[0].y = 100;
        Edoptions[1].y = Edoptions[0].y + Edoptions[0].height + 50;
        Edoptions[2].y = Edoptions[1].y + Edoptions[1].height + +50;

        DrawRectangleRec(Edoptions[0], GREEN);
        DrawRectangleRec(Edoptions[1], BLUE);
        DrawRectangleRec(Edoptions[2], RED);

        if (hoverButton(Edoptions[0]) && isMouseClicked())
        {
            ShoweditMenu = false;
            int selected = target_index;
            target_index = -1;
            TraceLog(LOG_INFO, "Careoke: Starting Index: %d", selected);
            return (Nex){ACTION_PLAY, Y + CardHeight + margin, selected};
        }

        if (hoverButton(Edoptions[2]) && isMouseRleassed())
        {
            int selected = target_index;
            target_index = -1;
            TraceLog(LOG_INFO, "Careoke: Deleting Index: %d", selected);
            RemoveCardEx(AppData, tmpEditData, selected + 1);
            ShoweditMenu = false;
            return (Nex){ACTION_CALIBRATE, Y + CardHeight + margin, 0};
        }

        DrawText(
            "PLAY",
            Edoptions[0].x + Edoptions[0].width / 2 - MeasureText("PLAY", 50) / 2,
            Edoptions[0].y + Edoptions[0].height / 2 - MeasureTextHeight("PLAY", 50) / 2,
            50,
            BLACK);

        DrawText(
            "EDIT",
            Edoptions[1].x + Edoptions[1].width / 2 - MeasureText("EDIT", 50) / 2,
            Edoptions[1].y + Edoptions[1].height / 2 - MeasureTextHeight("EDIT", 50) / 2,
            50,
            BLACK);

        DrawText(
            "DELETE",
            Edoptions[2].x + Edoptions[2].width / 2 - MeasureText("DELETE", 50) / 2,
            Edoptions[2].y + Edoptions[2].height / 2 - MeasureTextHeight("DELETE", 50) / 2,
            50,
            BLACK);
        EndScissorMode();
    }

    if (hoverButton(bufRec) && !ShoweditMenu)
    {
        if (hoveredIndex != index)
        {
            hoveredIndex = index;
            playAnim = 0.0f;
            thcikAnim = 0.0f;
        }
        playAnim += 300.0f * GetFrameTime();
        thcikAnim += 20.0f * GetFrameTime();
    }
    else if (hoveredIndex == index)
    {
        playAnim -= 300.0f * GetFrameTime();
        thcikAnim -= 20.0f * GetFrameTime();
    }

    if (hoveredIndex == index)
    {
        if (playAnim > maxAnim)
            playAnim = maxAnim;
        if (playAnim < 0.0f)
            playAnim = 0.0f;
        if (thcikAnim > 10)
            thcikAnim = 10;
        if (thcikAnim < 0.0f)
            thcikAnim = 0.0f;

        float p = playAnim / maxAnim;
        float rotation = p * 90.0f;
        Rectangle HovPlay = {
            .x = cardX,
            .y = cardY,
            .width = playAnim,
            .height = CardHeight};
        DrawRectangleRec(HovPlay, (Color){166, 102, 25, 255});
        DrawRectangleLinesEx(bufRec, thcikAnim, (Color){83, 52, 22, 255});
        float maxRadius = Vector2Length((Vector2){playWidth / 2.0f, playHeight / 2.0f});
        float radius = playWidth / 2.0f + (maxRadius - playWidth / 2.0f) * p;
        DrawPoly((Vector2){cardX + 30 + playWidth / 2.0f, cardY + CardHeight / 2.0f}, 3, radius, rotation, BLACK);

        if (playAnim <= 0.0f && !hoverButton(bufRec))
            hoveredIndex = -1;
    }
    else
        DrawPoly((Vector2){cardX + 30 + playWidth / 2.0f, cardY + CardHeight / 2.0f}, 3, playWidth / 2.0f, 0.0f, BLACK);

    if (!ShoweditMenu && enter && !hoverButton(eBoundbox) && hoverButton(bufRec) && isMouseClicked())
        return (Nex){ACTION_PLAY, Y + CardHeight + margin, index};

    else
        return (Nex){ACTION_NONE, Y + CardHeight + margin, 0};
}

enum OPT DrawPlay()
{
    if (!ShoweditMenu && IsKeyPressed(KEY_ESCAPE))
    {
        enter = false;
        return NONE;
    }

    Rlocal.x = 50;
    Rlocal.y = close.y;
    Rlocal.width = 250;
    Rlocal.height = 100;
    Rlibrary.x = 50 + Rlocal.width + 100;
    Rlibrary.y = close.y;
    Rlibrary.width = Rlocal.width;
    Rlibrary.height = Rlocal.height;
    Rectangle BgLoc = {
        .width = (DropB1.x - Rlocal.x) + ((DropB2.x + DropB2.width) - DropB1.x) + (DropB1.x - Rlocal.x),
        .height = (DropB1.y + DropB1.height) - (Rlocal.height + Rlocal.y) + 20,
        .x = Rlocal.x,
        .y = Rlocal.y + Rlocal.height};
    DropB1.x = 0 + 60;
    DropB1.y = ((GetScreenHeight() / 2) - (GetScreenHeight() - GetScreenHeight() * 0.7f)) + 100;
    DropB1.width = (GetScreenWidth() - 180) / 2;
    if (showContinue && scrin == LOCAL)
        DropB1.height = (GetScreenHeight() - DropB1.y) - 250;
    else
        DropB1.height = (GetScreenHeight() - DropB1.y) - 50;
    Discard1.width = 70;
    Discard1.height = 70;
    Discard1.x = DropB1.x + DropB1.width - Discard1.width - 7;
    Discard1.y = DropB1.y + 7;
    DropB2.x = 60 + DropB1.width + 60;
    DropB2.y = DropB1.y;
    DropB2.width = (GetScreenWidth() - 180) / 2;
    if (showContinue && scrin == LOCAL)
        DropB2.height = (GetScreenHeight() - DropB1.y) - 250;
    else
        DropB2.height = (GetScreenHeight() - DropB1.y) - 50;
    Discard2.width = 70;
    Discard2.height = 70;
    Discard2.x = DropB2.x + DropB2.width - Discard2.width - 7;
    Discard2.y = DropB2.y + 7;
    UrlBox.x = ((60 + 60 + DropB1.width) + DropB2.width / 2) - (MeasureText("Drop your Lrc file Here :D", 20) / 2);
    UrlBox.y = DropB2.y + (DropB2.height / 2) + 40 + 20,
    UrlBox.width = MeasureText("Drop your Lrc file Here :D", 20),
    UrlBox.height = 40;
    close.x = (GetScreenWidth() - GetScreenWidth() * 0.1f) + 50;
    close.y = (((GetScreenHeight() / 2) - (GetScreenHeight() - GetScreenHeight() * 0.1f) / 2)) + 50;
    ButContinue.x = DropB1.x;
    ButContinue.width = DropB1.width + DropB2.width + 60;
    ButContinue.height = 100;
    ButContinue.y = DropB1.y + DropB1.height + (250 / 2 - ButContinue.height / 2);

    DrawRectangle(
        0,
        0,
        GetScreenWidth(),
        GetScreenHeight(),
        (Color){151, 168, 122, 255});

    DrawText(
        "X",
        (GetScreenWidth() - GetScreenWidth() * 0.1f) + 50,
        (((GetScreenHeight() / 2) - (GetScreenHeight() - GetScreenHeight() * 0.1f) / 2)) + 50,
        50, BLACK);
    DrawRectangleRec(close, (Color){0, 0, 0, 0});

    DrawRectangleRec(Rlocal, Rhcolor);
    DrawText("Local", (Rlocal.x + Rlocal.width / 2) - (MeasureText("Local", 50) / 2), (Rlocal.y + Rlocal.height / 2) - (MeasureTextHeight("Local", 50) / 2), 50, WHITE);
    DrawRectangleRec(Rlibrary, Rlcolor);
    DrawText("Library", (Rlibrary.x + Rlibrary.width / 2) - (MeasureText("Library", 50) / 2), (Rlibrary.y + Rlibrary.height / 2) - (MeasureTextHeight("Library", 50) / 2), 50, WHITE);

    if (scrin != LOCAL && hoverButton(Rlocal))
        Rhcolor.a = 255 / 2;
    else
        Rhcolor.a = 255;
    if (scrin != LIBRARY && hoverButton(Rlibrary))
        Rlcolor.a = 255 / 2;
    else
        Rlcolor.a = 255;

    if (hoverButton(Rlocal) && isMouseClicked())
        scrin = LOCAL;
    if (hoverButton(Rlibrary) && isMouseClicked())
        scrin = LIBRARY;

    if (scrin == LOCAL && IsFileDropped())
    {
        FilePathList droppedFiles = LoadDroppedFiles();

        for (int i = 0; i < (int)droppedFiles.count; i++)
        {
            if (filePathCounter < MAX_FILEPATH_RECORDED)
            {
                const char *currentPath = droppedFiles.paths[i];

                if (IsFileExtension(currentPath, ".mp3") || IsFileExtension(currentPath, ".lrc"))
                {
                    if (IsFileExtension(currentPath, ".mp3") && isMp3)
                        errTime = 3000.0f;
                    else if (IsFileExtension(currentPath, ".lrc") && isLrc)
                        errTime = 3000.0f;
                    else
                    {
                        int pathLen = strlen(currentPath) + 1;
                        filePaths[filePathCounter] = (char *)RL_CALLOC(pathLen, sizeof(char));
                        strcpy(filePaths[filePathCounter], currentPath);
                        if (IsFileExtension(filePaths[filePathCounter], ".mp3"))
                        {
                            isMp3 = true;
                            inMp3 = filePathCounter;
                        }
                        else
                        {
                            isLrc = true;
                            inLrc = filePathCounter;
                        }
                        filePathCounter++;
                        TraceLog(LOG_INFO, "%s", currentPath);
                    }
                }
                else
                {
                    errTime = 3000.0f;
                }
            }
        }
        UnloadDroppedFiles(droppedFiles);
    }

    if (mode == NOT)
        if (isLrc && isMp3 && filePathCounter == 2)
            showContinue = 1;
    // mode = PLAYING;
    if (scrin == LOCAL)
    {
        if (filePathCounter == 0)
        {
            inMp3 = -1;
            inLrc = -1;
            isLrc = 0;
            isMp3 = 0;
        }

        if (filePathCounter < 2)
            showContinue = 0;

        if (inMp3 != -1 && filePaths[inMp3] && tmpMp3Path == NULL)
        {
            TraceLog(LOG_INFO, "%s", filePaths[inMp3]);
            if (DropB1.width <= MeasureText(GetFileName(filePaths[inMp3]), 40))
            {
                size_t size_tmpMp3Path = ((DropB1.width - MeasureText("...", 40)) / 40);
                tmpMp3Path = malloc(size_tmpMp3Path + 4);
                strncpy(tmpMp3Path, GetFileName(filePaths[inMp3]), size_tmpMp3Path);
                tmpMp3Path[size_tmpMp3Path] = '\0';
                strcat(tmpMp3Path, "...");
            }
            else
            {
                tmpMp3Path = malloc(strlen(GetFileName(filePaths[inMp3])) + 1);
                strcpy(tmpMp3Path, GetFileName(filePaths[inMp3]));
            }
        }

        if (inLrc != -1 && filePaths[inLrc] && tmpLrcPath == NULL)
        {
            TraceLog(LOG_INFO, "%s", filePaths[inLrc]);
            if (DropB1.width <= MeasureText(GetFileName(filePaths[inLrc]), 40))
            {
                size_t size_tmpLrcPath = ((DropB1.width - MeasureText("...", 40)) / 40);
                tmpLrcPath = malloc(size_tmpLrcPath + 4);
                strncpy(tmpLrcPath, GetFileName(filePaths[inLrc]), size_tmpLrcPath);
                tmpLrcPath[size_tmpLrcPath] = '\0';
                strcat(tmpLrcPath, "...");
            }
            else
            {
                tmpLrcPath = malloc(strlen(GetFileName(filePaths[inLrc])) + 1);
                strcpy(tmpLrcPath, GetFileName(filePaths[inLrc]));
            }
        }

        DrawRectangleRec(BgLoc, Rhcolor);

        DrawText(
            "Let's Get Singing~!",
            ((GetScreenWidth() / 2) - (MeasureText("Let's Get Singing~!", 50) / 2)),
            ((GetScreenHeight() / 2) - (GetScreenHeight() - GetScreenHeight() * 0.7f)),
            50, Textcol);

        DrawRectangleRec(DropB1, (Color){191, 162, 140, 255 / 2});
        if (!isMp3)
            DrawRectangleLinesEx(
                DropB1,
                5,
                (Color){85, 94, 83, 255});
        else
            DrawRectangleLinesEx(
                DropB1,
                7,
                (Color){0, 128, 0, 255});
        if (!isMp3)
            DrawText(
                "Drop your Music Here :3",
                (60 + DropB1.width / 2) - (MeasureText("Drop your Music Here :3", 40) / 2),
                DropB1.y + (DropB1.height / 2),
                40,
                (Color){252, 249, 234, 255});
        else
        {
            DrawText(
                TextFormat("%s", tmpMp3Path),
                (60 + DropB1.width / 2) - (MeasureText(tmpMp3Path, 40) / 2),
                DropB1.y + (DropB1.height / 2),
                40,
                (Color){252, 249, 234, 255});
            DrawRectangleRec(Discard1, RED);
            DrawText(
                "X",
                (Discard1.x + Discard1.width / 2) - (MeasureText("X", 50) / 2),
                (Discard1.y + (Discard1.height / 2)) - (MeasureTextHeight("X", 50) / 2),
                50,
                BLACK);

            if (hoverButton(Discard1) && isMouseClicked())
            {
                TraceLog(LOG_INFO, "CAREOKE: FREE %s", filePaths[inMp3]);
                free(filePaths[inMp3]);
                filePaths[inMp3] = NULL;
                free(tmpMp3Path);
                tmpMp3Path = NULL;
                filePathCounter--;
                if (inLrc != -1 && inLrc > inMp3)
                {
                    filePaths[inLrc - 1] = filePaths[inLrc];
                    filePaths[inLrc] = NULL;
                    inLrc--;
                }
                inMp3 = -1;
                isMp3 = false;
            }
        }

        DrawRectangleRec(DropB2, (Color){191, 162, 140, 255 / 2});
        if (!isLrc)
            DrawRectangleLinesEx(
                DropB2,
                5,
                (Color){85, 94, 83, 255});
        else
            DrawRectangleLinesEx(
                DropB2,
                7,
                (Color){0, 128, 0, 255});
        if (!isLrc)
        {
            DrawText(
                "Drop your Lrc file Here :D",
                ((60 + 60 + DropB1.width) + DropB2.width / 2) - (MeasureText("Drop your Lrc file Here :D", 40) / 2),
                DropB2.y + (DropB2.height / 2),
                40,
                (Color){252, 249, 234, 255});
            DrawText(
                "If you don't have an LRC file\n Look here (click to get it)",
                ((60 + 60 + DropB1.width) + DropB2.width / 2) - (MeasureText("If you don't have an LRC file\n Look here (click to get it)", 20) / 2),
                DropB2.y + (DropB2.height / 2) + 40 + 20,
                20,
                BLUE);
            DrawRectangleRec(
                UrlBox,
                (Color){0, 0, 0, 0});
            if (hoverButton(UrlBox) && isMouseClicked())
                OpenURL("https://lrclib.net/");
        }
        else
        {
            DrawText(
                TextFormat("%s", tmpLrcPath),
                ((60 + 60 + DropB1.width) + DropB2.width / 2) - (MeasureText(tmpLrcPath, 40) / 2),
                DropB2.y + (DropB2.height / 2),
                40,
                (Color){252, 249, 234, 255});
            DrawRectangleRec(Discard2, RED);
            DrawText(
                "X",
                (Discard2.x + Discard2.width / 2) - (MeasureText("X", 50) / 2),
                (Discard2.y + (Discard2.height / 2)) - (MeasureTextHeight("X", 50) / 2),
                50,
                BLACK);

            if (hoverButton(Discard2) && isMouseClicked())
            {
                TraceLog(LOG_INFO, "CAREOKE: FREE %s", filePaths[inLrc]);

                free(filePaths[inLrc]);
                free(tmpLrcPath);
                filePaths[inLrc] = NULL;
                tmpLrcPath = NULL;
                filePathCounter--;
                if (inMp3 != -1 && inMp3 > inLrc)
                {
                    filePaths[inMp3 - 1] = filePaths[inMp3];
                    filePaths[inMp3] = NULL;
                    inMp3--;
                }
                inLrc = -1;
                isLrc = false;
            }
        }
    }
    else
    {
        DrawRectangleRec(BgLoc, Rlcolor);
        if (cards.count < 1)
        {
            DrawText(
                "Add Music Through Local :/",
                (BgLoc.x + BgLoc.width / 2) - MeasureText("Add Music Through Local :/", 50) / 2,
                (BgLoc.y + BgLoc.height / 2) - MeasureTextHeight("Add Music Through Local :/", 50) / 2,
                50,
                BLACK);
        }
        else
        {
            Nex Nval = {0};
            if (!ShoweditMenu)
                scrollOffset -= GetMouseWheelMove() * 40;
            int TotalHeight = 0;
            int Cardmargin = 50;

            for (int i = 0; i < cards.count; i++)
            {
                int cardHeight = MeasureTextHeight(TextFormat("%s\n%ds | Last Score: %d%%", cards.card[i].name, cards.card[i].length, cards.card[i].score), 40) + 40 * 2;

                TotalHeight += cardHeight + Cardmargin;
            }

            int maxScroll = TotalHeight - BgLoc.height + Cardmargin;
            if (maxScroll < 0)
                maxScroll = 0;

            if (scrollOffset < 0)
                scrollOffset = 0;

            if (scrollOffset > maxScroll)
                scrollOffset = maxScroll;

            BeginScissorMode(BgLoc.x, BgLoc.y, BgLoc.width, BgLoc.height);
            for (int i = 0; i < cards.count; i++)
            {
                Nval = DrawLibCard(BgLoc.x, BgLoc.y - scrollOffset, BgLoc.width, Nval.cY, cards.card[i], i);

                if (Nval.Act == ACTION_PLAY)
                {
                    if (filePaths[0] != NULL)
                        free(filePaths[0]);

                    if (filePaths[1] != NULL)
                        free(filePaths[1]);

                    int pathLen = strlen(cards.card[Nval.Optindex].musicPath) + 1;
                    filePaths[0] = calloc(pathLen, sizeof(char));
                    strcpy(filePaths[0], cards.card[Nval.Optindex].musicPath);

                    pathLen = strlen(cards.card[Nval.Optindex].lrcPath) + 1;
                    filePaths[1] = calloc(pathLen, sizeof(char));
                    strcpy(filePaths[1], cards.card[Nval.Optindex].lrcPath);

                    filePathCounter = MAX_FILEPATH_RECORDED;
                    mode = PLAYING;

                    break;
                }
                if (Nval.Act == ACTION_CALIBRATE)
                {
                    ReadOKEData(AppData, &cards, &sett);
                }
            }
            if (!ShoweditMenu)
                EndScissorMode();
        }
    }

    if (showContinue && scrin == LOCAL)
    {
        if (hoverButton(ButContinue))
        {
            ColCont.a = 255 / 2;
            DrawRectangleRec(ButContinue, ColCont);
        }
        else
        {
            ColCont.a = 255;
            DrawRectangleRec(ButContinue, ColCont);
        }
        DrawText(
            "PLAY",
            ButContinue.x + ((ButContinue.width / 2) - (MeasureText("PLAY", 50) / 2)),
            ButContinue.y + (ButContinue.height / 2) - (MeasureTextHeight("PLAY", 50) / 2),
            50,
            (Color){139, 187, 146, 255});
        if (hoverButton(ButContinue) && isMouseClicked())
            ShowSave = true;

        if (ShowSave)
        {
            if (sett.auto_save != 0)
            {
                MusicTrack tmpCard = {0};
                tmpCard.musicPath = filePaths[inMp3];
                tmpCard.lrcPath = filePaths[inLrc];
                tmpCard.name = strdup(GetFileName(filePaths[inMp3]));
                tmpCard.songPath = "=0=";
                Music tmpMus = LoadMusicStream(filePaths[inMp3]);
                if (IsMusicValid(tmpMus))
                {
                    tmpCard.length = GetMusicTimeLength(tmpMus);
                    UnloadMusicStream(tmpMus);
                }
                if (AddNewCardEx(AppData, tmpEditData, tmpCard))
                    exit(1);
                ReadOKEData(AppData, &cards, &sett);
                mode = PLAYING;
                ShowSave = false;
            }
            else
            {
                DrawRectangle(0, 0, GetScreenWidth(), GetScreenHeight(), (Color){0, 0, 0, 255 / 1.5});
                Rectangle save = {0};
                Rectangle butSave = {0};
                Rectangle butCancle = {0};
                Rectangle popCross = {0};
                Rectangle butTickAsave = {0};
                save.width = MeasureText("Would you Like to Save\nIt in the library?", 50) + 100;
                save.height = GetScreenHeight() * 0.30f;
                save.x = GetScreenWidth() / 2 - save.width / 2;
                save.y = GetScreenHeight() / 2 - save.height / 2;
                butSave.width = save.width * 0.35f;
                butCancle.width = butSave.width;
                butSave.height = save.height * 0.25f;
                butCancle.height = butSave.height;
                butSave.y = save.y + save.height - butSave.height - 20;
                butCancle.y = butSave.y;
                butSave.x = save.x + 35;
                butCancle.x = butSave.x + butSave.width + 60;
                popCross.width = popCross.height = 50;
                popCross.x = (save.x + save.width) - popCross.width;
                popCross.y = save.y;
                butTickAsave.x = save.x + 35;
                butTickAsave.y = butSave.y + MeasureTextHeight("Always Auto save in library?", 30) - 100;
                butTickAsave.width = 40;
                butTickAsave.height = 40;

                DrawRectangleRec(
                    save,
                    (Color){101, 146, 135, 255});

                DrawText(
                    "X",
                    popCross.x + ((popCross.width / 2) - (MeasureText("X", 35) / 2)),
                    popCross.y + ((popCross.height / 2) - (MeasureTextHeight("X", 35) / 2)),
                    35,
                    BLACK);

                DrawRectangleRec(
                    popCross,
                    (Color){0, 0, 0, 0});

                if (hoverButton(popCross) && isMouseClicked())
                    ShowSave = false;

                DrawText(
                    "Would you Like to Save\nIt in the library?",
                    save.x + 35,
                    save.y + 35,
                    50,
                    (Color){177, 211, 185, 255});

                if (hoverButton(butTickAsave), isMouseClicked())
                    ticked = !ticked;

                if (ticked)
                    DrawRectangleLinesEx(butTickAsave, 4, (Color){161, 70, 70, 255});
                else
                    DrawRectangleRec(butTickAsave, (Color){161, 70, 70, 255});
                DrawText(
                    "Always Auto save in library?",
                    butTickAsave.x + butTickAsave.width + 20,
                    butTickAsave.y + (butTickAsave.height / 2 - MeasureTextHeight("Always Auto save in library?", 30) / 2),
                    30,
                    (Color){195, 204, 155, 255});

                DrawRectangleRec(butSave, SaveButcol);
                DrawText(
                    "Save",
                    butSave.x + ((butSave.width / 2) - MeasureText("Save", 40) / 2),
                    butSave.y + ((butSave.height / 2) - MeasureTextHeight("Save", 40) / 2),
                    40,
                    (Color){255, 229, 191, 255});

                DrawRectangleRec(butCancle, CancelButcol);
                DrawText(
                    "No",
                    butCancle.x + ((butCancle.width / 2) - MeasureText("No", 40) / 2),
                    butCancle.y + ((butCancle.height / 2) - MeasureTextHeight("No", 40) / 2),
                    40,
                    (Color){255, 229, 191, 255});

                if (hoverButton(butSave))
                    SaveButcol.a = 200;
                else if (hoverButton(butCancle))
                    CancelButcol.a = 200;
                else
                {
                    SaveButcol.a = 255;
                    CancelButcol.a = 255;
                }

                if (hoverButton(butCancle) && isMouseClicked())
                {
                    if (ticked)
                        SetSettingDataEx(AppData, tmpEditData, SETTING_AUTO_SAVE, "1");
                    ReadOKEData(AppData, &cards, &sett);
                    mode = PLAYING;
                    ShowSave = false;
                }

                if (hoverButton(butSave) && isMouseClicked())
                {
                    MusicTrack tmpCard = {0};
                    tmpCard.musicPath = filePaths[inMp3];
                    tmpCard.lrcPath = filePaths[inLrc];
                    tmpCard.name = strdup(GetFileName(filePaths[inMp3]));
                    tmpCard.songPath = "=0=";
                    Music tmpMus = LoadMusicStream(filePaths[inMp3]);
                    if (IsMusicValid(tmpMus))
                    {
                        tmpCard.length = GetMusicTimeLength(tmpMus);
                        UnloadMusicStream(tmpMus);
                    }
                    if (AddNewCardEx(AppData, tmpEditData, tmpCard))
                        exit(1);
                    if (ticked)
                        SetSettingDataEx(AppData, tmpEditData, SETTING_AUTO_SAVE, "1");
                    else
                        SetSettingDataEx(AppData, tmpEditData, SETTING_AUTO_SAVE, "0");
                    ReadOKEData(AppData, &cards, &sett);
                    ShowSave = false;
                    mode = PLAYING;
                }
            }
        }
    }

    if ((hoverButton(DropB1) || hoverButton(DropB2)) && !hoverButton(Discard1) && !hoverButton(Discard2))
        DropBoxHovered = 1;
    else
        DropBoxHovered = 0;

    if (enter == true)
    {
        if (scrin == LOCAL && filePathCounter < 2 && DropBoxHovered && isMouseClicked())
        {
            char *tmpFilePaths = NULL;
            if (filePathCounter == 1)
            {
                tmpFilePaths = strdup(tinyfd_openFileDialog(
                    "Careoke - Pick your ammo",
                    "",
                    2,
                    filters,
                    ".mp3, .lrc",
                    0));
                if (tmpFilePaths == NULL)
                    TraceLog(LOG_ERROR, "CAREOKE: There was a error during taking the file input");

                else
                {
                    if (IsFileExtension(tmpFilePaths, ".mp3") || IsFileExtension(tmpFilePaths, ".lrc"))
                    {
                        if (!IsFileExtension(tmpFilePaths, GetFileExtension(filePaths[filePathCounter - 1])))
                        {
                            int pathLen = strlen(tmpFilePaths) + 1;
                            filePaths[filePathCounter] = RL_CALLOC(pathLen, sizeof(char));
                            strcpy(filePaths[filePathCounter], tmpFilePaths);
                            if (IsFileExtension(filePaths[filePathCounter], ".mp3"))
                            {
                                isMp3 = true;
                                inMp3 = filePathCounter;
                            }
                            else
                            {
                                isLrc = true;
                                inLrc = filePathCounter;
                            }
                            filePathCounter++;
                        }
                    }
                    else
                        errTime = 3000.0f;
                }
            }

            if (filePathCounter == 0)
            {
                tmpFilePaths = strdup(tinyfd_openFileDialog(
                    "Careoke - Pick your ammo",
                    "",
                    2,
                    filters,
                    ".mp3, .lrc",
                    1));
                if (tmpFilePaths == NULL)
                    TraceLog(LOG_ERROR, "CAREOKE: There was a error during taking the file input");

                else
                {
                    if (memchr(tmpFilePaths, '|', strlen(tmpFilePaths)))
                    {
                        char *currentPath1 = strtok(tmpFilePaths, "|");
                        char *currentPath2 = strtok(NULL, "|");
                        if (((IsFileExtension(currentPath1, ".mp3") || IsFileExtension(currentPath1, ".lrc"))) || (IsFileExtension(currentPath2, ".mp3") || IsFileExtension(currentPath2, ".lrc")))
                        {
                            if (IsFileExtension(currentPath1, ".mp3") || IsFileExtension(currentPath1, ".lrc"))
                            {
                                int pathLen = strlen(currentPath1) + 1;
                                filePaths[filePathCounter] = RL_CALLOC(pathLen, sizeof(char));
                                strcpy(filePaths[filePathCounter], currentPath1);
                                if (IsFileExtension(filePaths[filePathCounter], ".mp3"))
                                {
                                    isMp3 = true;
                                    inMp3 = filePathCounter;
                                }
                                else
                                {
                                    isLrc = true;
                                    inLrc = filePathCounter;
                                }
                                filePathCounter++;
                            }
                            if (IsFileExtension(currentPath2, ".mp3") || IsFileExtension(currentPath2, ".lrc"))
                            {
                                int pathLen = strlen(currentPath2) + 1;
                                filePaths[filePathCounter] = RL_CALLOC(pathLen, sizeof(char));
                                strcpy(filePaths[filePathCounter], currentPath2);
                                if (IsFileExtension(filePaths[filePathCounter], ".mp3"))
                                {
                                    isMp3 = true;
                                    inMp3 = filePathCounter;
                                }
                                else
                                {
                                    isLrc = true;
                                    inLrc = filePathCounter;
                                }
                                filePathCounter++;
                            }
                        }
                        else
                            errTime = 3000.0f;
                    }
                    else
                    {
                        if ((IsFileExtension(tmpFilePaths, ".mp3") || IsFileExtension(tmpFilePaths, ".lrc")))
                        {
                            int pathLen = strlen(tmpFilePaths) + 1;
                            filePaths[filePathCounter] = RL_CALLOC(pathLen, sizeof(char));
                            strcpy(filePaths[filePathCounter], tmpFilePaths);
                            if (IsFileExtension(filePaths[filePathCounter], ".mp3"))
                            {
                                isMp3 = true;
                                inMp3 = filePathCounter;
                            }
                            else
                            {
                                isLrc = true;
                                inLrc = filePathCounter;
                            }
                            filePathCounter++;
                        }
                        else
                            errTime = 3000.0f;
                    }
                }
            }
        }
    }

    if (errTime > 0)
    {
        ShowMessage("Please Insert a Valid file / file format", 40, CENTER, RED, 20);
        errTime -= GetFrameTime();
    }

    enter = true;
    if (hoverButton(close) && isMouseClicked())
    {
        enter = false;
        return NONE;
    }
    return PLAY;
}

enum OPT DrawSett()
{
    if (IsKeyPressed(KEY_ESCAPE))
        return NONE;

    close.x = (GetScreenWidth() - GetScreenWidth() * 0.15f) + 50;
    close.y = (((GetScreenHeight() / 2) - (GetScreenHeight() - GetScreenHeight() * 0.15f) / 2)) + 50;

    DrawRectangleRec(Subwindow, (Color){100, 100, 100, 200});

    DrawText("X", (GetScreenWidth() - GetScreenWidth() * 0.15f) + 50, (((GetScreenHeight() / 2) - (GetScreenHeight() - GetScreenHeight() * 0.15f) / 2)) + 50, 50, BLACK);
    DrawRectangleRec(close, (Color){0, 0, 0, 0});
    if (hoverButton(close) && isMouseClicked())
        return NONE;
    return SETTINGS;
}

enum OPT DrawCre()
{
    if (IsKeyPressed(KEY_ESCAPE))
        return NONE;

    close.x = (GetScreenWidth() - GetScreenWidth() * 0.15f) + 50;
    close.y = (((GetScreenHeight() / 2) - (GetScreenHeight() - GetScreenHeight() * 0.15f) / 2)) + 50;

    raylib.Head = "Raylib: Graphics library";
    raylib.body = "Raylib is a simple graphic library or C, made by ray-san\nIt is used as the base of this game";
    raylib.rec = (Rectangle){
        Subwindow.x + 50,
        Subwindow.y + close.y + 50,
        MeasureText(raylib.body, 15) + 40,
        MeasureTextHeight(raylib.Head, 30) + MeasureTextHeight(raylib.body, 20) + 40,
    };
    raylib.CardColor = (Color){96, 116, 86, 255};
    raylib.TextColor = BLACK;

    libtinyfiledialogs.Head = "tinyfiledialogs";
    libtinyfiledialogs.body = "tiny file dialogs is libaray that allows you to make\nPop up dialouges, Like the file manager dialouges";
    libtinyfiledialogs.rec = (Rectangle){
        Subwindow.x + 50 + raylib.rec.width + 20,
        Subwindow.y + close.y + 50,
        MeasureText(libtinyfiledialogs.body, 15) + 40,
        MeasureTextHeight(libtinyfiledialogs.Head, 30) + MeasureTextHeight(libtinyfiledialogs.body, 20) + 40,
    };
    libtinyfiledialogs.CardColor = (Color){96, 116, 86, 255};
    libtinyfiledialogs.TextColor = BLACK;

    Colorhunt.Head = "ColorHunt";
    Colorhunt.body = "Color Hunt is an open collection of beautiful color palettes,\ncreated by Gal Shir. Most of the color here are taken from their pallets";
    Colorhunt.rec = (Rectangle){
        Subwindow.x + 50 + raylib.rec.width + 20 + libtinyfiledialogs.rec.width + 20,
        Subwindow.y + close.y + 50,
        MeasureText(Colorhunt.body, 15) + 40,
        MeasureTextHeight(Colorhunt.Head, 30) + MeasureTextHeight(Colorhunt.body, 20) + 40,
    };
    Colorhunt.CardColor = (Color){96, 116, 86, 255};
    Colorhunt.TextColor = BLACK;

    j1gggs.Head = "j1gggs";
    j1gggs.body = "j1gggs is a Music artist whom i am a very fan of The Backgroud Music\nis from 'From The Start(Mewofy)' By him";
    j1gggs.rec = (Rectangle){
        Subwindow.x + 50,
        Subwindow.y + close.y + 50 + raylib.rec.height + 20,
        MeasureText(j1gggs.body, 15) + 40,
        MeasureTextHeight(j1gggs.Head, 30) + MeasureTextHeight(j1gggs.body, 20) + 40,
    };
    j1gggs.CardColor = (Color){96, 116, 86, 255};
    j1gggs.TextColor = BLACK;

    if (Image_seal < 1)
    {

        InitImages();
        raylib.img = tRay;
        libtinyfiledialogs.img = tLibtinyfiledialogs;
        Colorhunt.img = tColorhunt;
        j1gggs.img = tJ1gggs;
    }

    DrawRectangleRec(Subwindow, (Color){100, 100, 100, 200});
    DrawCard(raylib);
    DrawCard(libtinyfiledialogs);
    DrawCard(Colorhunt);
    DrawCard(j1gggs);

    DrawText(
        "Devloped by Tillua467",
        credit.x + ((credit.width / 2) - MeasureText("Devloped by Tillua467", 50) / 2),
        close.y,
        50,
        BLACK);

    DrawText(
        "With the Help of....",
        credit.x + ((credit.width / 2) - MeasureText("With Help of....", 50) / 2),
        close.y + 50 + 15, // close.y + font size of the previous text + padding
        40,
        BLACK);

    DrawText(
        "X",
        (GetScreenWidth() - GetScreenWidth() * 0.15f) + 50,
        (((GetScreenHeight() / 2) - (GetScreenHeight() - GetScreenHeight() * 0.15f) / 2)) + 50, // + padding
        50,
        BLACK);

    // Close bound box
    DrawRectangleRec(close, (Color){0, 0, 0, 0});
    if (hoverButton(close) && isMouseClicked())
        return NONE;
    return CREDIT;
}

int DrawPlayMenu()
{
    if (!isWindowFocus && WindowShouldClose())
        showExit = true;
    Subwindow.x = (((GetScreenWidth() / 2) - (GetScreenWidth() - GetScreenWidth() * 0.15f) / 2));
    Subwindow.y = (((GetScreenHeight() / 2) - (GetScreenHeight() - GetScreenHeight() * 0.15f) / 2));
    Subwindow.width = (GetScreenWidth() - GetScreenWidth() * 0.15f);
    Subwindow.height = (GetScreenHeight() - GetScreenHeight() * 0.15f);

    if (mode != NOT)
        return 2;

    if (option != NONE)
        isWindowFocus = true;
    else
        isWindowFocus = false;

    DrawText(
        "C",
        ((GetScreenWidth() / 2) - (MeasureText("Careoke", Scale(120)) / 2)) + Scale(120),
        (((GetScreenHeight() / 2) - Scale(125))),
        Scale(120),
        Ccol);

    DrawText(
        "areoke",
        ((GetScreenWidth() / 2) - (MeasureText("areoke", Scale(50)) / 2)),
        (GetScreenHeight() / 2) - Scale(100),
        Scale(50),
        Tcol);

    DrawRectangle(
        ((GetScreenWidth() / 2) - (MeasureText("areoke", Scale(50)) / 2)) + Scale(40),
        (GetScreenHeight() / 2) - Scale(50),
        Scale(200),
        Scale(25),
        Bocol);

    play.x = ((GetScreenWidth() / 2) - (MeasureText("Careoke", Scale(50)) / 2)) - Scale(75);
    play.y = (GetScreenHeight() / 2) + Scale(40);
    DrawRectangleRec(play, Butcol1);
    setting.x = play.x;
    setting.y = (GetScreenHeight() / 2) + Scale(40 + 75 + 15);
    DrawRectangleRec(setting, Butcol2);
    credit.x = play.x;
    credit.y = (GetScreenHeight() / 2) + Scale(40 + 75 + 106);
    DrawRectangleRec(credit, Butcol3);
    Exit.x = play.x;
    Exit.y = (GetScreenHeight() / 2) + Scale(40 + 75 + 106 * 2);
    DrawRectangleRec(Exit, Butcol4);

    // version
    DrawText(VERSION, Scale(10), GetScreenHeight() - Scale(50), Scale(50), BLACK);
    DrawText(TYPE, Scale(20) + MeasureText(VERSION, Scale(50)), GetScreenHeight() - Scale(50), Scale(30), RED);
    DrawRectangleRec(Exit, Butcol4);

    // version
    DrawText(VERSION, 10, GetScreenHeight() - 50, 50, BLACK);
    DrawText(TYPE, 20 + MeasureText(VERSION, 50), GetScreenHeight() - 50, 30, RED);

    DrawText(
        "PLAY",
        play.x + ((play.width / 2) - MeasureText("PLAY", Scale(50)) / 2),
        play.y + Scale(15),
        Scale(50), Textcol);
    DrawText(
        "SETTINGS",
        setting.x + ((setting.width / 2) - MeasureText("SETTINGS", Scale(50)) / 2),
        setting.y + Scale(15),
        Scale(50), Textcol);
    DrawText(
        "CREDITS",
        credit.x + ((credit.width / 2) - MeasureText("CREDITS", Scale(50)) / 2),
        credit.y + Scale(15),
        Scale(50), Textcol);
    DrawText(
        "EXIT",
        Exit.x + ((Exit.width / 2) - MeasureText("EXIT", Scale(50)) / 2),
        Exit.y + Scale(15),
        Scale(50), Textcol);

    if (!showExit)
    {
        if (!isWindowFocus)
        {
            if (hoverButton(play))
                Butcol1.a = 150;
            else
                Butcol1.a = 255;

            if (hoverButton(setting))
                Butcol2.a = 150;
            else
                Butcol2.a = 255;

            if (hoverButton(credit))
                Butcol3.a = 150;
            else
                Butcol3.a = 255;

            if (hoverButton(Exit))
                Butcol4.a = 150;
            else
                Butcol4.a = 255;
        }

        if (isMouseClicked())
        {
            if (hoverButton(play))
                option = PLAY;
            if (hoverButton(setting))
                option = SETTINGS;
            if (hoverButton(credit))
                option = CREDIT;
            if (hoverButton(Exit))
                showExit = true;
        }
    }

    if (showExit)
    {
        DrawRectangle(0, 0, GetScreenWidth(), GetScreenHeight(), (Color){0, 0, 0, 255 / 1.5});
        ExitWindow.width = GetScreenHeight() * 0.75f;
        ExitWindow.height = GetScreenHeight() * 0.20f;
        ExitWindow.x = GetScreenWidth() / 2 - ExitWindow.width / 2;
        ExitWindow.y = GetScreenHeight() / 2 - ExitWindow.height / 2;
        ExitButton1.width = ExitWindow.width * 0.35f;
        ExitButton2.width = ExitButton1.width;
        ExitButton1.height = ExitWindow.height * 0.25f;
        ExitButton2.height = ExitButton1.height;
        ExitButton1.y = ExitWindow.y + ExitWindow.height - ExitButton1.height - Scale(20);
        ExitButton2.y = ExitButton1.y;
        ExitButton1.x = ExitWindow.x + Scale(35);
        ExitButton2.x = ExitButton1.x + ExitButton1.width + Scale(60);

        DrawRectangleRec(
            ExitWindow,
            (Color){101, 146, 135, 255});

        DrawText(
            "Would you Like to Exit?",
            ExitWindow.x + Scale(35),
            ExitWindow.y + Scale(35),
            Scale(50),
            (Color){177, 211, 185, 255});

        DrawRectangleRec(ExitButton1, ExitButcol1);
        DrawText(
            "Exit",
            ExitButton1.x + ((ExitButton1.width / 2) - MeasureText("Exit", Scale(40)) / 2),
            ExitButton1.y + ((ExitButton1.height / 2) - MeasureTextHeight("Exit", Scale(40)) / 2),
            Scale(40),
            (Color){255, 229, 191, 255});
        DrawRectangleRec(ExitButton2, ExitButcol2);
        DrawText(
            "Cancle",
            ExitButton2.x + ((ExitButton2.width / 2) - MeasureText("Cancle", Scale(40)) / 2),
            ExitButton2.y + ((ExitButton2.height / 2) - MeasureTextHeight("Cancle", Scale(40)) / 2),
            Scale(40),
            (Color){255, 229, 191, 255});

        if (hoverButton(ExitButton1))
            ExitButcol1.a = 200;
        else if (hoverButton(ExitButton2))
            ExitButcol2.a = 200;
        else
        {
            ExitButcol1.a = 255;
            ExitButcol2.a = 255;
        }

        if (hoverButton(ExitButton1) && isMouseClicked())
            return 1;
        if (hoverButton(ExitButton2) && isMouseClicked())
            showExit = false;
    }

    if (mode == NOT)
    {
        if (option == PLAY)
            option = DrawPlay();
        else if (option == SETTINGS)
            option = DrawSett();
        else if (option == CREDIT)
            option = DrawCre();
        else
            idk();
    }

    return 0;
}