#include "gfxlib.h"
#ifdef SDL_PLATFORM_APPLE
#include <dirent.h>
#else
#include <io.h>
#endif

void showFontsDir(const char* path, const char* ext)
{
    char buff[256] = { 0 };
    int32_t i = 0, height = 0, y = 10;

    const int32_t cmx = getMaxX();
    const int32_t cmy = getMaxY();

#ifdef SDL_PLATFORM_APPLE
    DIR* dir;
    struct dirent* ent;

    //try to open dir first
    if ((dir = opendir(path)))
    {
        //scan font dir
        while ((ent = readdir(dir)))
        {
            //skip if not regular files, not GFX font files
            if ((ent->d_type != DT_REG) || !strstr(ent->d_name, ext)) continue;

            //format related path
            snprintf(buff, sizeof(buff), "%s/%s", path, ent->d_name);

            //try to load this font file
            loadFont(buff, 0);
            snprintf(buff, sizeof(buff), "%s - The quick brown fox jumps over the lazy dog", ent->d_name);
            
            const GFX_FONT* font = getFont();
            if (!font) continue;

            //view all size of font
            for (i = 0; i <= font->hdr.subFonts; i++)
            {
                if (font->hdr.subFonts > 0) setFontSize(i);
                height = getFontHeight(buff);

                //have limit line
                if (y > cmy - height)
                {
                    waitUserInput();
                    clearDrawBuffer();
                    y = 10;
                }

                //draw font
                writeText(10, y, RGB_WHITE, 0, buff);
                horizLine(0, y + height + 1, cmx, RGB_BLUE);
                y += (height + 3);
            }

            //display font contents on screen
            renderDrawBuffer();
            freeFont(0);
        }

        closedir(dir);
        waitUserInput();
    }
#else
    //build file path
    snprintf(buff, sizeof(buff), "%s/*%s", path, ext);

    //search fonts directory
    _finddata_t fileInfo;
    const intptr_t hfile = _findfirst(buff, &fileInfo);
    if (hfile == -1) return;

    do {
        snprintf(buff, sizeof(buff), "%s/%s", path, fileInfo.name);
        loadFont(buff, 0);
		const GFX_FONT* font = getFont();
		if (!font) continue;
        
		//print view font message
        snprintf(buff, sizeof(buff), "%s - The quick brown fox jumps over the lazy dog", fileInfo.name);

        //view all size of font
        for (i = 0; i <= font->hdr.subFonts; i++)
        {
            if (font->hdr.subFonts > 0) setFontSize(i);
            height = getFontHeight(buff);

            //have limit line
            if (y > cmy - height)
            {
                waitUserInput();
                clearDrawBuffer();
                y = 10;
            }

            //draw font
            writeText(10, y, RGB_WHITE, 0, buff);
            horizLine(0, y + height + 1, cmx, RGB_BLUE);
            y += (height + 3);
        }

        //display font contents on screen
        renderDrawBuffer();
        freeFont(0);
    } while (!_findnext(hfile, &fileInfo));

    _findclose(hfile);
    waitUserInput();
#endif
}

void gfxFontView()
{
    if (!initScreen(800, 600, 32, false, "GFXLIB Fonts")) return;
    showFontsDir("assets", ".xfn");
    cleanup();
}
