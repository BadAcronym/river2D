#include "river2D_main.h"
#include "rv_print_macros.h"

#include "pd_path.h"

#include <stdio.h>

#define bufsize 32

s_global StringView fpsIdent          = { .data = "showFPS",      .size = 7  };
s_global StringView canvasWidthIdent  = { .data = "canvasWidth",  .size = 11 };
s_global StringView canvasHeightIdent = { .data = "canvasHeight", .size = 12 };
s_global StringView windowWidthIdent  = { .data = "windowWidth",  .size = 11 };
s_global StringView windowHeightIdent = { .data = "windowHeight", .size = 12 };

void rvLoadConfig
(
    RiverConfig *config
){
    if(!config)
    {
        RV_ERROR("*config is nullptr.");
        return;
    }
    u32 parsedWidthCanvas  = 0;
    u32 parsedHeightCanvas = 0;
    u32 parsedWidthWindow  = 0;
    u32 parsedHeightWindow = 0;

    StringView codePath = pdCstrSV(RV_CONFIG_PATH);
    u08        code     = pdVerifyPath(codePath);

    if(code == PD_TYPE_FILE)
    {
        FILE *file = fopen(RV_CONFIG_PATH, "r");
        if(!file)
        {
            RV_ERROR("could not open file '%s' for reading.", RV_CONFIG_PATH);
            return;
        }

        char buf[bufsize];
        while(fgets(buf, bufsize, file))
        {
            StringView buffer;
            buffer.data = buf;
            buffer.size = bufsize;

            const char* fpsloc = pdSVFind(fpsIdent, buffer);
            if(fpsloc)
            {
                bool foundShowFps = *(fpsloc + fpsIdent.size + 2) == '1' ||
                                    *(fpsloc + fpsIdent.size + 2) == 't';
                if(!foundShowFps)
                {
                    continue;
                }
                config->choices |= RV_CHOICE_SHOW_FPS_BIT;
                RV_DEBUG("parsed result: showFPS: true");
                continue;
            }

            const char* cWidthloc = pdSVFind(canvasWidthIdent, buffer);
            if(cWidthloc)
            {
                for(u32 i = 0; i < bufsize; ++i)
                {
                    if(cWidthloc + canvasWidthIdent.size + 2 + i - buf > bufsize)
                    {
                        break;
                    }

                    char digit = *(cWidthloc + canvasWidthIdent.size + 2 + i);
                    if(digit < 0x30 || digit > 0x39)
                    {
                        break;
                    }
                    parsedWidthCanvas *= 10;
                    parsedWidthCanvas += (u32)(digit - 0x30);
                }

                RV_DEBUG("parsed result: canvasWidth: %u", parsedWidthCanvas);
                config->canvasWidth = parsedWidthCanvas;
                continue;
            }

            const char* cHeightloc = pdSVFind(canvasHeightIdent, buffer);
            if(cHeightloc)
            {
                for(u32 i = 0; i < bufsize; ++i)
                {
                    if(cHeightloc + canvasHeightIdent.size + 2 + i - buf > bufsize)
                    {
                        break;
                    }

                    char digit = *(cHeightloc + canvasHeightIdent.size + 2 + i);
                    if(digit < 0x30 || digit > 0x39)
                    {
                        break;
                    }
                    parsedHeightCanvas *= 10;
                    parsedHeightCanvas += (u32)(digit - 0x30);
                }

                RV_DEBUG("parsed result: canvasHeight: %u", parsedHeightCanvas);
                config->canvasHeight = parsedHeightCanvas;
                continue;
            }

            const char* wWidthloc = pdSVFind(windowWidthIdent, buffer);
            if(wWidthloc && (wWidthloc + windowWidthIdent.size + 2 - buf) < bufsize)
            {
                for(u32 i = 0; i < bufsize; ++i)
                {
                    if(wWidthloc + windowWidthIdent.size + 2 + i - buf > bufsize)
                    {
                        break;
                    }

                    char digit = *(wWidthloc + windowWidthIdent.size + 2 + i);
                    if(digit < 0x30 || digit > 0x39)
                    {
                        break;
                    }
                    parsedWidthWindow *= 10;
                    parsedWidthWindow += (u32)(digit - 0x30);
                }

                RV_DEBUG("parsed result: windowWidth: %u", parsedWidthWindow);
                config->windowWidth = parsedWidthWindow;
                continue;
            }

            const char* wHeightloc = pdSVFind(windowHeightIdent, buffer);
            if(wHeightloc && (wHeightloc + windowHeightIdent.size + 2 - buf) < bufsize)
            {
                for(u32 i = 0; i < bufsize; ++i)
                {
                    if(wHeightloc + windowHeightIdent.size + 2 + i - buf > bufsize)
                    {
                        break;
                    }

                    char digit = *(wHeightloc + windowHeightIdent.size + 2 + i);
                    if(digit < 0x30 || digit > 0x39)
                    {
                        break;
                    }
                    parsedHeightWindow *= 10;
                    parsedHeightWindow += (u32)(digit - 0x30);
                }

                RV_DEBUG("parsed result: windowHeight: %u", parsedHeightWindow);
                config->windowHeight = parsedHeightWindow;
                continue;
            }
        }

        fclose(file);
    }
    else if(code == PD_TYPE_ERROR)
    {
        RV_WARN("can't find the file '%s', default config loaded.", RV_CONFIG_PATH);
    }
    else if(code == PD_TYPE_DIRECTORY)
    {
        RV_WARN("'%s' is a directory! Default config loaded.", RV_CONFIG_PATH);
    }
    else if(code == PD_TYPE_OTHER)
    {
        RV_WARN("unknown filetype for '%s', default config loaded.", RV_CONFIG_PATH);
    }

    if(!parsedWidthCanvas)
    {
        config->canvasWidth = 1280;
    }
    if(!parsedHeightCanvas)
    {
        config->canvasHeight = 720;
    }
    if(!parsedWidthWindow)
    {
        config->windowWidth = 1920;
    }
    if(!parsedHeightWindow)
    {
        config->windowHeight = 1080;
    }
}

// handle non-parallel cases
// bool rvInsideArea
// (
//     const Coordinates *point,
//     const Area        *area
// ){
//     return(point->x > area->upLeft.x && point->x < area->upRight.x &&
//            point->y > area->upLeft.y && point->y < area->lowRight.y);
// }

bool rvInsideRect
(
    const Coordinates *point,
    const Rect        *rect
){
    return(point->x > rect->upLeft.x && point->x < rect->lowRight.x &&
           point->y > rect->upLeft.y && point->y < rect->lowRight.y);
}

void rvCreateButton
(
    EngineData       *engine,
    rvButtonSettings *settings
){
    f32 imgWidth  = (f32)settings->img->width;
    f32 imgHeight = (f32)settings->img->height;

    f32 f32Width  = (f32)settings->name->size *
                    (f32)(settings->charsize + settings->spacing) / imgWidth;
    f32 f32Height = (f32)settings->charsize / imgHeight;

    f32 offsetX = (settings->point.x - f32Width  / 2.0f) * (f32)imgWidth;
    f32 offsetY = (settings->point.y - f32Height / 2.0f) * (f32)imgHeight;

    if(settings->alignment == RV_ALIGN_TOPLEFT   ||
       settings->alignment == RV_ALIGN_TOPCENTER ||
       settings->alignment == RV_ALIGN_TOPRIGHT
    ){
        offsetY = settings->point.y * (f32)imgHeight;
    }

    if(settings->alignment == RV_ALIGN_BOTTOMLEFT   ||
       settings->alignment == RV_ALIGN_BOTTOMCENTER ||
       settings->alignment == RV_ALIGN_BOTTOMRIGHT
    ){
        offsetY = (settings->point.y - f32Height) * imgHeight;
    }

    if(settings->alignment == RV_ALIGN_TOPLEFT    ||
       settings->alignment == RV_ALIGN_CENTERLEFT ||
       settings->alignment == RV_ALIGN_BOTTOMLEFT
    ){
        offsetX = settings->point.x * imgWidth;
    }

    if(settings->alignment == RV_ALIGN_TOPRIGHT    ||
       settings->alignment == RV_ALIGN_CENTERRIGHT ||
       settings->alignment == RV_ALIGN_BOTTOMRIGHT
    ){
        offsetX = (settings->point.x - f32Width) * imgWidth;
    }

    settings->button->area.upLeft.x   = offsetX / imgWidth;
    settings->button->area.upLeft.y   = offsetY / imgHeight;
    settings->button->area.lowRight.x = settings->button->area.upLeft.x + f32Width;
    settings->button->area.lowRight.y = settings->button->area.upLeft.y + f32Height;

    settings->button->name = *settings->name;

    rvLoadTextSettings set = {0};
    set.image    = settings->img;
    set.sv       = *settings->name;
    set.font     = settings->font;
    set.spacing  = settings->spacing;
    set.charsize = settings->charsize;
    set.offsetX  = (u32)offsetX;
    set.offsetY  = (u32)offsetY;

    rvLoadText(engine, &set);
}
