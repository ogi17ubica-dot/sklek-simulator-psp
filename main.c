#include <pspkernel.h>
#include <pspdebug.h>
#include <pspctrl.h>
#include <pspdisplay.h>
#include <pspiofilemgr.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

PSP_MODULE_INFO("Sklek Simulator Rebirth", 0, 1, 0);
PSP_MAIN_THREAD_ATTR(THREAD_ATTR_USER);

#define SAVE_DIR "ms0:/PSP/SAVEDATA/SKLEKREBIRTH"
#define SAVE_FILE SAVE_DIR "/save.dat"

typedef struct {
    unsigned long long coins, strength, pushups;
    int rebirths, strengthLv, coinLv, autoLv, pets, equipped, crits;
    int dailyClaimed;
    int achievements;
} SaveData;

static SaveData g = {0,0,0,0,1,1,0,0,0,0,0,0};
static int page = 0, selected = 0;
static int combo = 0, comboFrames = 0;
static char notice[96] = "Dobrodosao u Sklek Simulator!";
static int noticeFrames = 240;
static unsigned int rng = 0x12345678;

static unsigned int rand_u32(void) {
    rng ^= rng << 13; rng ^= rng >> 17; rng ^= rng << 5;
    return rng;
}
static unsigned long long strength_gain(void) {
    unsigned long long v = (unsigned long long)g.strengthLv * (100 + g.rebirths * 50) / 100;
    v = v * (100 + g.equipped * 10) / 100;
    return v ? v : 1;
}
static unsigned long long coin_gain(void) {
    unsigned long long v = (unsigned long long)g.coinLv * (100 + g.rebirths * 15) / 100;
    return v ? v : 1;
}
static void say(const char *s) {
    strncpy(notice, s, sizeof(notice)-1);
    notice[sizeof(notice)-1] = 0;
    noticeFrames = 180;
}
static void save_game(void) {
    sceIoMkdir("ms0:/PSP", 0777);
    sceIoMkdir("ms0:/PSP/SAVEDATA", 0777);
    sceIoMkdir(SAVE_DIR, 0777);
    SceUID fd = sceIoOpen(SAVE_FILE, PSP_O_WRONLY | PSP_O_CREAT | PSP_O_TRUNC, 0777);
    if (fd >= 0) {
        sceIoWrite(fd, &g, sizeof(g));
        sceIoClose(fd);
        say("Napredak je sacuvan na Memory Stick.");
    } else say("Greska pri cuvanju napretka.");
}
static void load_game(void) {
    SceUID fd = sceIoOpen(SAVE_FILE, PSP_O_RDONLY, 0777);
    if (fd >= 0) {
        int n = sceIoRead(fd, &g, sizeof(g));
        sceIoClose(fd);
        if (n != sizeof(g)) {
            g = (SaveData){0,0,0,0,1,1,0,0,0,0,0,0};
            say("Novi sejv zapocet.");
        }
    }
}
static void check_achievements(void) {
    if (g.pushups >= 1 && !(g.achievements & 1)) { g.achievements |= 1; g.coins += 50; say("Dostignuce: Prvi sklek! +50 novcica"); }
    if (g.pushups >= 100 && !(g.achievements & 2)) { g.achievements |= 2; g.coins += 250; say("Dostignuce: 100 sklekova! +250"); }
    if (g.pushups >= 1000 && !(g.achievements & 4)) { g.achievements |= 4; g.coins += 1000; say("Dostignuce: 1000 sklekova! +1000"); }
    if (g.rebirths >= 1 && !(g.achievements & 8)) { g.achievements |= 8; g.coins += 500; say("Dostignuce: Prvi Rebirth! +500"); }
}
static void pushup(void) {
    unsigned long long sg = strength_gain(), cg = coin_gain();
    int critical = (rand_u32() % 100) < 6;
    if (comboFrames > 0) combo++; else combo = 1;
    comboFrames = 90;
    if (combo > 50) combo = 50;
    if (critical) { sg *= 3; cg *= 3; g.crits++; }
    int bonus = (combo / 5) * 5;
    if (bonus > 50) bonus = 50;
    cg += cg * bonus / 100;
    g.strength += sg; g.coins += cg; g.pushups++;
    if (critical) say("KRITICNI SKLEK! x3 NAGRADA!");
    check_achievements();
}
static void buy_item(void) {
    if (page == 1) {
        if (selected == 0) {
            unsigned long long cost = 25ULL * g.strengthLv;
            if (g.coins >= cost) { g.coins -= cost; g.strengthLv++; say("Snaga po skleku je unapredjena."); }
            else say("Nemate dovoljno novcica.");
        } else if (selected == 1) {
            unsigned long long cost = 30ULL * g.coinLv;
            if (g.coins >= cost) { g.coins -= cost; g.coinLv++; say("Zarada novcica je unapredjena."); }
            else say("Nemate dovoljno novcica.");
        } else {
            unsigned long long cost = 120ULL * (g.autoLv + 1);
            if (g.coins >= cost) { g.coins -= cost; g.autoLv++; say("Kupljen auto-sklek nivo."); }
            else say("Nemate dovoljno novcica.");
        }
    } else if (page == 2) {
        unsigned long long need = 250ULL * (g.rebirths + 1);
        if (g.strength >= need) {
            g.rebirths++; g.strength = 0; g.strengthLv = 1; g.coinLv = 1; g.autoLv = 0;
            say("REBIRTH! Trajni multiplikator je povecan.");
            check_achievements();
        } else say("Nedovoljno snage za Rebirth.");
    } else if (page == 3) {
        unsigned long long cost = 150ULL * (g.pets + 1);
        if (g.pets < 3 && g.coins >= cost) {
            g.coins -= cost; g.pets++; g.equipped = g.pets;
            say("Jaje otvoreno! Novi pet daje bonus.");
        } else if (g.pets >= 3) say("Maksimalno 3 petova.");
        else say("Nemate dovoljno novcica za jaje.");
    }
    save_game();
}
static void draw(void) {
    pspDebugScreenClear();
    pspDebugScreenSetXY(0,0);
    pspDebugScreenPrintf("================================================\n");
    pspDebugScreenPrintf("          SKLEK SIMULATOR: REBIRTH  [PSP]\n");
    pspDebugScreenPrintf("================================================\n\n");
    pspDebugScreenPrintf(" NOVCICI: %-12llu SNAGA: %-12llu\n", g.coins, g.strength);
    pspDebugScreenPrintf(" SKLEKOVI: %-11llu REBIRTH: %d\n", g.pushups, g.rebirths);
    pspDebugScreenPrintf(" SNAGA/SKLEK: %llu   NOVCICI/SKLEK: %llu\n\n", strength_gain(), coin_gain());
    pspDebugScreenPrintf("  [LEFT/RIGHT] MENI: ");
    if (page==0) pspDebugScreenPrintf("ARENA\n");
    else if (page==1) pspDebugScreenPrintf("SHOP\n");
    else if (page==2) pspDebugScreenPrintf("REBIRTH\n");
    else pspDebugScreenPrintf("JAJA & PETOVI\n");
    pspDebugScreenPrintf("------------------------------------------------\n");
    if (page==0) {
        pspDebugScreenPrintf("\n\n             PRITISNI X ZA SKLEK!\n\n");
        pspDebugScreenPrintf("             COMBO: x%d\n", combo);
        pspDebugScreenPrintf("             KRITICNI SKLEKOVI: %d\n", g.crits);
        pspDebugScreenPrintf("             AUTO-SKLEK: %d / sek\n", g.autoLv);
    } else if (page==1) {
        pspDebugScreenPrintf("  %c Snaga po skleku Lv.%d  - %llu novcica\n",selected==0?'>':' ',g.strengthLv,25ULL*g.strengthLv);
        pspDebugScreenPrintf("  %c Novcici po skleku Lv.%d - %llu novcica\n",selected==1?'>':' ',g.coinLv,30ULL*g.coinLv);
        pspDebugScreenPrintf("  %c Auto-sklek Lv.%d        - %llu novcica\n",selected==2?'>':' ',g.autoLv,120ULL*(g.autoLv+1));
        pspDebugScreenPrintf("\n  GORE/DOLE izbor, O kupovina.\n");
    } else if (page==2) {
        pspDebugScreenPrintf("\n Rebirth resetuje snagu i nadogradnje.\n");
        pspDebugScreenPrintf(" Potrebna snaga: %llu\n",250ULL*(g.rebirths+1));
        pspDebugScreenPrintf(" Trajni bonus: x%.2f\n",1.0+g.rebirths*0.5);
        pspDebugScreenPrintf("\n Pritisni O da izvrsiš Rebirth.\n");
    } else {
        pspDebugScreenPrintf("\n Obicno jaje - %d/3 petova\n",g.pets);
        pspDebugScreenPrintf(" Cena sledeceg jajeta: %llu novcica\n",150ULL*(g.pets+1));
        pspDebugScreenPrintf(" Svaki pet daje +10%% snage.\n");
        pspDebugScreenPrintf("\n Pritisni O da kupis jaje.\n");
    }
    pspDebugScreenPrintf("\n------------------------------------------------\n");
    pspDebugScreenPrintf(" X: SKLEK   O: KUPI/POTVRDI   LEFT/RIGHT: MENI\n");
    pspDebugScreenPrintf(" UP/DOWN: IZBOR   START: SACUVAJ   SELECT: IZLAZ\n\n");
    pspDebugScreenPrintf(" %s\n", noticeFrames>0?notice:"");
    pspDebugScreenPrintf("\n Napredak se cuva na Memory Stick-u.");
    sceDisplayWaitVblankStart();
}
int main(void) {
    SceCtrlData pad, old;
    int frame = 0;
    sceCtrlSetSamplingCycle(0);
    sceCtrlSetSamplingMode(PSP_CTRL_MODE_ANALOG);
    pspDebugScreenInit();
    load_game();
    memset(&old,0,sizeof(old));
    while (1) {
        sceCtrlReadBufferPositive(&pad,1);
        unsigned int pressed = pad.Buttons & ~old.Buttons;
        if (pressed & PSP_CTRL_CROSS) { if (page==0) pushup(); else buy_item(); }
        if (pressed & PSP_CTRL_LEFT) { page=(page+3)%4; selected=0; }
        if (pressed & PSP_CTRL_RIGHT) { page=(page+1)%4; selected=0; }
        if (pressed & PSP_CTRL_UP) { selected=(selected+2)%3; }
        if (pressed & PSP_CTRL_DOWN) { selected=(selected+1)%3; }
        if (pressed & PSP_CTRL_CIRCLE) buy_item();
        if (pressed & PSP_CTRL_START) save_game();
        if (pressed & PSP_CTRL_SELECT) { save_game(); sceKernelExitGame(); }
        if (comboFrames>0) comboFrames--; else combo=0;
        frame++;
        if (g.autoLv>0 && frame%60==0) {
            g.strength += strength_gain() * g.autoLv;
            g.coins += coin_gain() * g.autoLv;
            g.pushups += g.autoLv;
            check_achievements();
        }
        if (noticeFrames>0) noticeFrames--;
        if (frame%300==0) save_game();
        draw();
        old=pad;
        sceKernelDelayThread(16666);
    }
    return 0;
}
