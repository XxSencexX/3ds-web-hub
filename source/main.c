#include <3ds.h>
#include <stdio.h>

typedef struct {
    const char *name;
    const char *url;
    const char *note;
} Service;

static const Service services[] = {
    {
        "YouTube",
        "https://www.youtube.com/",
        "The old 3DS browser may not support modern YouTube."
    },
    {
        "Roblox",
        "https://www.roblox.com/",
        "Roblox cannot run natively on 3DS; use a supported device."
    }
};

static void draw_menu(PrintConsole *top, PrintConsole *bottom, int selected) {
    consoleSelect(top);
    printf("\x1b[1;1H3DS WEB HUB\n");
    printf("\x1b[3;1HWeb shortcuts for your 3DS\n\n");
    for (int i = 0; i < 2; ++i) {
        printf("%s %s\n", i == selected ? ">" : " ", services[i].name);
    }
    printf("\n\x1b[8;1HThis is homebrew, not a native port.\n");
    printf("\x1b[10;1HUP/DOWN  Select\n");
    printf("\x1b[11;1HA        Details\n");
    printf("\x1b[12;1HSTART    Exit\n");

    consoleSelect(bottom);
    printf("\x1b[1;1HSelected service\n\n");
    printf("%s\n\n", services[selected].name);
    printf("Press A for the link and\ncompatibility information.\n");
}

static void draw_details(PrintConsole *top, PrintConsole *bottom, int selected) {
    consoleSelect(top);
    printf("\x1b[1;1H%s\n\n", services[selected].name);
    printf("Open this link on a compatible\n");
    printf("browser or another device:\n\n");
    printf("%s\n\n", services[selected].url);
    printf("%s\n", services[selected].note);

    consoleSelect(bottom);
    printf("\x1b[1;1HCompatibility\n\n");
    printf("The 3DS browser is legacy software.\n");
    printf("If the page does not load, use a\n");
    printf("current phone, tablet, or computer.\n\n");
    printf("B  Back to services\n");
}

int main(void) {
    gfxInitDefault();
    consoleInit(GFX_TOP, NULL);
    PrintConsole top = *consoleGetDefault();
    consoleInit(GFX_BOTTOM, NULL);
    PrintConsole bottom = *consoleGetDefault();

    int selected = 0;
    bool details = false;
    draw_menu(&top, &bottom, selected);

    while (aptMainLoop()) {
        hidScanInput();
        u32 kDown = hidKeysDown();

        if (kDown & KEY_START) break;

        if (details) {
            if (kDown & KEY_B) {
                details = false;
                draw_menu(&top, &bottom, selected);
            }
        } else {
            if (kDown & KEY_UP) {
                selected = (selected + 1) % 2;
                draw_menu(&top, &bottom, selected);
            } else if (kDown & KEY_DOWN) {
                selected = (selected + 1) % 2;
                draw_menu(&top, &bottom, selected);
            } else if (kDown & KEY_A) {
                details = true;
                draw_details(&top, &bottom, selected);
            }
        }

        gspWaitForVBlank();
        gfxFlushBuffers();
        gfxSwapBuffers();
    }

    gfxExit();
    return 0;
}
