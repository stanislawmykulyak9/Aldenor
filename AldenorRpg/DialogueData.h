#pragma once
#include "DialogueManager.h"

inline void InitDialogues(DialogueManager& dm) {
    // ID 1: Rozmowa z Mieszkancem (spina Quest 1 - amulet oraz Quest 2 - ork)
    DialogueTree villagerDialogue;
    villagerDialogue.id = 1;
    villagerDialogue.defaultStartNodeId = 1;

    // Jesli Quest 2 jest na etapie 10 (ork pokonany), rozmowa startuje od wezla 20
    villagerDialogue.conditionalStarts = {
        { { 2, QuestState::Active, 10 }, 20 }
    };

    villagerDialogue.nodes = {
        // --- Standardowe powitanie ---
        {
            1, "Mieszkaniec",
            "Witaj, podrozniku. Niewielu zapuszcza sie w te strony bez dobrego powodu.",
            2,{}
        },
        // --- Glowny hub wyborow ---
        {
            2, "Mieszkaniec", "", -1,
            {
            // Opcja pojawia sie tylko po podniesieniu amuletu ze stolu (flaga z Quest 1)
            {
                "Pokaz znaleziony amulet", 10, DialogueIcon::Quest, true,
                { -1, QuestState::Active, -1, "has_amulet", "", "amulet_shown_to_villager" },
                { "", -1, "amulet_shown_to_villager" }, false, true
            },
        // Opcja pojawia sie, gdy Quest 2 jeszcze nie wystartowal
        {
            "Potrzebujesz pomocy?", 12, DialogueIcon::Quest, true,
            { 2, QuestState::NotStarted }
        },
        // Opcja widoczna w trakcie polowania na orka (Quest 2, etap 5)
        {
            "Gdzie szukac tego orka?", 14, DialogueIcon::Talk, false,
            { 2, QuestState::Active, 5 }
        },
        {
            "Co to za miejsce?", 16, DialogueIcon::Talk, false
        },
        {
            "Bywaj.", -1, DialogueIcon::Exit, false
        }
    }
},
// --- Sciezka amuletu ---
{
    10, "Arkelas",
    "Znalazlem ten amulet na stole. Wiesz, do kogo nalezy?",
    11,{}
},
{
    11, "Mieszkaniec",
    "To stary symbol straznikow z polnocy. Lepiej trzymaj go przy sobie.",
    2,{} // wraca do menu wyborow (opcja bedzie juz wyszarzona)
},
// --- Zlecenie na orka (odpala Quest 2 w QuestManagerze) ---
{
    12, "Arkelas",
    "Wygladasz na zmartwionego. Cos sie stalo ??",
    13,{}
},
{
    13, "Mieszkaniec",
    "Na wschodzie grasuje ork. Odcial nam droge przez trakt.\nJesli sie go pozbedziesz, zaplace.",
    -1,
    {
        {
            "Zajme sie nim.", 15, DialogueIcon::Quest, true,
            {},
            { "", 2 } // startQuestId = 2 ("Protector of the weak")
        },
        {
            "Nie teraz.", 2, DialogueIcon::Talk, false
        }
    }
},
{
    15, "Mieszkaniec",
    "Bogowie niech maja cie w opiece. Wroc, gdy bedzie po wszystkim.",
    -1,{}
},
{
    14, "Mieszkaniec",
    "Kreci sie za korytarzem na wschodzie. Uwazaj na jego topor.",
    2,{}
},
{
    16, "Mieszkaniec",
    "Stara stanica na skraju Aldenor. Kiedys tetnila zyciem,\ndzis zostaly tylko kamienie i szczury.",
    2,{}
},
// --- Oddanie zadania po zabiciu orka (Quest 2, etap 10) ---
{
    20, "Mieszkaniec",
    "Widze krew na ostrzu... Ork naprawde nie zyje?",
    21,{}
},
{
    21, "Arkelas",
    "Trakt jest wolny. Nie sprawi wam juz klopotu.",
    22,{}
},
{
    22, "Mieszkaniec",
    "Dziekuje za pokonanie orka! Wez to zloto, zasluzyles.",
    -1,
    {
        {
            "Przyjmij nagrode", -1, DialogueIcon::Quest, true,
            {},
            { "talk_with_villager" } // triggerEvent -> konczy Quest 2 i daje nagrode
        }
    }
}
    };

    dm.AddDialogue(villagerDialogue);
}