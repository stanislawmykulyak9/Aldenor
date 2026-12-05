# Copilot Instructions
 
## General Guidelines
- Użytkownik chce, żeby przed wprowadzaniem zmian jasno pisać w czacie, co zamierzamy zrobić (zamiast ograniczać opis do panelu planu).

## Project-Specific Rules
- Dla dialogów w Aldenor RPG użytkownik chce oryginalny, kinowy interfejs dark fantasy inspirowany ogólnymi cechami gier takich jak Wiedźmin 3:
  - letterbox top 68px/bottom 250px
  - płynny zoom kamery 1.5→1.95 na midpoint gracza i NPC
  - speaking z wyśrodkowanym imieniem w starym złocie, linią i maks. dwiema linijkami typewriter
  - po E przejście do wyborów, 2–4 krótkie opcje, ważne złote, zwykłe off-white, odwiedzone szare, aktywny wiersz strzałką i subtelnym gradientem
- Paleta kolorów: slate/black, stone/steel, old gold, off-white, crimson
- Wymagane sprite sheety:
  - dialogue-icons.png 50x10 (5 ikon 10x10)
  - dialogue-ornaments.png 20x8 (strzałka 8x8, romb 12x8)
  - prompt-e.png 12x12, grafiki 1x skalowane 4x
- Architektura C++/Raylib:
  - DialogueManager, DialogueNode, DialogueChoice
  - Wybory mogą wywoływać QuestManager::TriggerEvent
- Nie kopiować dosłownie UI/tekstu innych gier.
- W Aldenor RPG użytkownik chce, by NPC na tym etapie używał jednego statycznego sprite'a 32×48 px zamiast spritesheeta; animacje są poza obecnym zakresem. Proponowana ścieżka assetu to assets/npc-villager.png.
- Klawisz R ma wykonywać pełny restart całej sesji; przejście przez otwarte drzwi wymagające klucza ma kończyć demo.