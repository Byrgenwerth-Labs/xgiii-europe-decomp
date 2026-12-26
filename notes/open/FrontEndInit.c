// FrontEndInit (XG3/src/FRONTEND.c, 0x00108F28, 1284 bytes): 16 of 321 instructions differ, all by the stack slot of an address
//
// OPEN: the compiler keeps six addresses inside gFrontEndVar on the stack (sw and lw between 10909C and 10939C), in the original in another order: 20, 12, 4, 8, 0, 16(sp) where ours has 12, 4, 0, 20, 16, 8(sp).
// The order comes from a table of common expressions whose size depends on how many instructions the function has at that stage. The original had at least two more there, which left no code: something stood here that was removed later,
// such as a value that is set again before anything reads it.
// It matches with `pFEVar->tweaks.verticalScale = 0.89f;` (the American release's value) directly in front of `pFEVar->tweaks.verticalScale = 1.066f;` (line 658), and line 657 is free for it. But it matches just as well with 1.0f there,
// or with `pFEVar->demoTimer = 30000;` in front of `pFEVar->demoTimer = 0;`: any assignment without an effect does it whose constant takes instructions of its own. Nothing in the executable shows which one it was, and the American
// release has the same free line without needing a statement there. So the text would be a guess, and the function stays here.
// Also free here: lines 678 to 696, behind the last call, where the American release sets the volumes and the audio mode.
// Tried, with the same slots or with more differences: a local for the font, `*ppFonts`, gFrontEndVar in place of pFEVar (18 to 57 differ), pointers to the other global structures, `else if` for the inner test of the languages, chained assignments
// of 0 and false, the conditions the other way round, the 0 stored twice, `= 0` in the declarations of i and j, the loops with other limits.

#include "common.h"

/*
================
FrontEndInit

Loads the menus that toDo stands for and prepares everything they need: language, fonts, the films of the riders, cups and shop, the first menu, the
memory card's screens, and the volumes
================
*/
void FrontEndInit(eFrontEndToDo toDo)
{
    sFrontEndClass *pFEVar = &gFrontEndVar;
    s32 i;

    FMPrepare(0x100000);
    GfxTex_Reset();
    XGSfxLvlInit(1);
    CheatInit();

    if (!ResLoad(gFEResNames[toDo], (void **) &pFEVar->pFrontEnd[toDo])) {
        exit(1);
    }
    pFEVar->pCurrFrontEnd = pFEVar->pFrontEnd[toDo];

    MpegLvlInit();
    InputSetVibrationFlags(INPUT_PAD_1, true);
    InputSetVibrationFlags(INPUT_PAD_2, true);

    if (toDo != FE_TODO_PAUSE && toDo != FE_TODO_PAUSENOR) {
        LanguageFrontEndInit(pFEVar->pCurrFrontEnd->pLanguages, gGameDataVar.language);
    } else {
        if (!gLanguageVar.pLanguage) {
            LanguageLvlInit(gGameDataVar.language);
        }
    }

    FontInit();
    FontSetFont(pFEVar->pCurrFrontEnd->ppFonts[0]);
    FontSetJustify(FONT_JUSTIFY_LEFT);
    FontSetKerning(true);

    pFEVar->bCoopModeCupDisplay = false;
    pFEVar->languageTemp = gGameDataVar.language;

    if (toDo == FE_TODO_FRONTEND) {
        CheatClearFlag(CHEAT_SUPER_RACE, -1);
        CheatClearFlag(CHEAT_INFINITE_AMMO, -1);
        CheatClearFlag(CHEAT_INFINITE_SHIELD, -1);

        gFontVar.bFrontEndActive = true;
        if (pFEVar->bFirstTimeEntry) {
            RiderStatsLapTimesReset();
        }
        pFEVar->bFirstTimeEntry = false;
        pFEVar->bScalePauseMenu = true;
        RiderStatsInit(pFEVar->pCurrFrontEnd->pRiderStatsRes);

        for (i = 0; i < 3; i++) {
            pFEVar->pFrontEnd[0]->pMovieBuffers[i]->header.upload = -16;
        }
        for (i = 0; i < 12; i++) {
            FEInitMovie(&pFEVar->movies[i], gFEMovieNames[i]);
        }
        for (i = 0; i < 6; i++) {
            FEInitMovie(&pFEVar->coopMovies[i], gFECoopMovieNames[i]);
        }
        for (i = 0; i < 4; i++) {
            s32 j;

            for (j = 0; j < 4; j++) {
                FEInitMovie(&pFEVar->cupMovies[i][j], gFECupMovieNames[i][j]);
            }
        }
        for (i = 0; i < 30; i++) {
            FEInitMovie(&pFEVar->shop.shopMovies[i], gFEMovieNames[i + 12]);
        }
        FEInitMovie(&pFEVar->shop.stopperMovies[0], gStopperNames[0]);
        FEInitMovie(&pFEVar->shop.stopperMovies[1], gStopperNames[1]);

        pFEVar->bTeamSelect = false;
        if (pFEVar->nextEntry != FE_ENTRY_IGNORE) {
            FrontEndEntry(pFEVar->nextEntry);
            pFEVar->nextEntry = FE_ENTRY_IGNORE;
        }
    }

    if (toDo == FE_TODO_DEBUGFRONT) {
        FESpecialActivated(0, FE_SPECIAL_D_SETDEF);
    }

    pFEVar->buttonConfig.bAwaitNextKey = false;
    pFEVar->buttonConfig.timeLastHit = 0;
    memset(pFEVar->buttonConfig.iconItems.pItems, 0, sizeof(pFEVar->buttonConfig.iconItems.pItems));
    memset(pFEVar->buttonConfig.legendItems.pItems, 0, sizeof(pFEVar->buttonConfig.legendItems.pItems));

    pFEVar->pCurrentMenu = pFEVar->pCurrFrontEnd->ppMenus[pFEVar->pCurrFrontEnd->startMenu];
    pFEVar->pPrevMenu = NULL;
    pFEVar->pCurrentMenu->currOption = pFEVar->pCurrentMenu->defaultOption;
    FESetCurrentOption(pFEVar->pCurrentMenu, true);

    pFEVar->bDoRace = true;
    pFEVar->bGameOptionsActive = false;
    pFEVar->dolbyToPlay = 0;
    pFEVar->bDPadRepeat = false;
    pFEVar->switchTime = 0;
    pFEVar->activePad = INPUT_PAD_1;
    pFEVar->bPad2Option = false;
    pFEVar->frameCount = 0;
    pFEVar->textYScroll = 123456.7f;
    pFEVar->raceResYScroll = 0.0f;
    pFEVar->isDoing = toDo;
    pFEVar->toDoNEW = toDo;
    pFEVar->bDontUseCoopMovies = false;
    pFEVar->bRefreshText = false;
    memset(pFEVar->pTextItem, 0, sizeof(pFEVar->pTextItem));

    pFEVar->bInputPlayerName1 = true;
    pFEVar->bInputPlayerName2 = false;

    pFEVar->memCardInfo.filename[0] = '\0';
    pFEVar->memCardInfo.pMessage = (char *) gLanguageVar.pLanguage->ppStringTable[263];
    pFEVar->memCardInfo.bConfirmMsg = false;
    pFEVar->memCardInfo.timeToRemoveMsg = 0;
    pFEVar->memCardInfo.mode = LOADSAVE_MODE_CONFIG_LOAD;
    pFEVar->memCardInfo.bWaiting = false;
    pFEVar->memCardInfo.setFileSoon = 0;
    gLoadSaveVar.loadSaveInfo.input = 0;
    pFEVar->pParentMenu = NULL;

    pFEVar->bPracticeMode = false;
    if (pFEVar->ePrevPracticeMenu >= FE_ENTRY_PRACTICE_TRK_1) {
        pFEVar->pPrevPracticeMenu = FEMenuEntry(pFEVar->ePrevPracticeMenu);
    } else {
        pFEVar->pPrevPracticeMenu = NULL;
    }

    pFEVar->numTasks = 0;
    memset(pFEVar->itemTasks, 0, sizeof(pFEVar->itemTasks) / 2);
    MemBlockAllocLo((memHandle *) &pFEVar->OnTopMenu.ppItems, 32 * sizeof(sFEItem *));
    pFEVar->OnTopMenu.numItems = 0;
    pFEVar->tweaks.verticalScale = 1.066f;
    FEApplyVerticalScale();

    pFEVar->confirmBox = FE_CONFIRM_NONE;
    pFEVar->bBackConfirm = false;
    pFEVar->pConfirmBoxTextItem = NULL;
    pFEVar->confirmBoxHitTime = 0;
    pFEVar->pwSfxPlayId = NULL;
    pFEVar->demoTimer = 0;
    pFEVar->VolumeSFXPlay = 1;

    if (pFEVar->pCurrFrontEnd->numSounds) {
        MemBlockAllocLo((memHandle *) &pFEVar->pwSfxPlayId, pFEVar->pCurrFrontEnd->numSounds * sizeof(s16));
    }

    XGSfxLvlReverb(11, 1);
}
