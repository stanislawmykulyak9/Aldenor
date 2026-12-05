#include "DialogueManager.h"
#include <algorithm>
#include <cmath>
#include <sstream>

void DialogueManager::AddDialogue(const DialogueTree& tree) {
    dialogues[tree.id] = tree;
}

void DialogueManager::Clear() {
    activeTree = nullptr;
    dialogues.clear();
    visitedStartNodes.clear();
    knownChoices.clear();
    active = false;
    justStarted = false;
    currentNodeId = -1;
    state = State::Speaking;
    visibleChoiceIndices.clear();
    selectedChoice = 0;
    visibleChars = 0.0f;
    letterboxProgress = 0.0f;
    focusPoint = { 0.0f, 0.0f };
}

void DialogueManager::LoadAssets(const char* iconsPath) {
    if (FileExists(iconsPath)) {
        iconsTexture = LoadTexture(iconsPath);
        SetTextureFilter(iconsTexture, TEXTURE_FILTER_POINT);
    }
}

void DialogueManager::Unload() {
    if (iconsTexture.id > 0) {
        UnloadTexture(iconsTexture);
        iconsTexture = { 0 };
    }
}

void DialogueManager::StartDialogue(
    int dialogueId,
    Vector2 playerPos,
    Vector2 npcPos,
    const Player& player,
    const QuestManager& questManager
) {
    auto it = dialogues.find(dialogueId);
    if (it == dialogues.end()) return;

    activeTree = &it->second;

    // Wybor wezla startowego na podstawie stanu zadan / flag / ekwipunku
    int startNode = activeTree->defaultStartNodeId;
    for (const ConditionalStart& cs : activeTree->conditionalStarts) {
        if (CheckCondition(cs.condition, player, questManager)) {
            startNode = cs.startNodeId;
            break;
        }
    }

    auto& visitedNodes = visitedStartNodes[dialogueId];
    if (std::find(visitedNodes.begin(), visitedNodes.end(), startNode) == visitedNodes.end()) {
        visitedNodes.push_back(startNode);
    }

    focusPoint = {
        roundf((playerPos.x + npcPos.x) * 0.5f + 32.0f),
        roundf((playerPos.y + npcPos.y) * 0.5f + 65.0f)
    };

    active = true;
    justStarted = true;
    EnterNode(startNode, player, questManager);
}

void DialogueManager::EnterNode(int nodeId, const Player& player, const QuestManager& qm) {
    DialogueNode* node = FindNode(activeTree, nodeId);
    if (!node) {
        EndDialogue();
        return;
    }

    currentNodeId = nodeId;
    visibleChars = 0.0f;
    selectedChoice = 0;

    auto& knownChoicesForNode = knownChoices[activeTree->id][nodeId];
    for (int i = 0; i < (int)node->choices.size(); ++i) {
        if (CheckCondition(node->choices[i].condition, player, qm) &&
            std::find(knownChoicesForNode.begin(), knownChoicesForNode.end(), i) == knownChoicesForNode.end()) {
            knownChoicesForNode.push_back(i);
        }
    }

    // Jesli wezel nie ma tekstu, ale ma wybory, od razu otwieramy liste opcji
    if (node->text.empty() && !node->choices.empty()) {
        BuildVisibleChoices(*node, player, qm);
        if (visibleChoiceIndices.empty()) {
            EndDialogue();
            return;
        }
        state = State::Choosing;
    }
    else {
        state = State::Speaking;
    }
}

void DialogueManager::BuildVisibleChoices(const DialogueNode& node, const Player& player, const QuestManager& qm) {
    visibleChoiceIndices.clear();
    for (int i = 0; i < (int)node.choices.size(); ++i) {
        const DialogueChoice& choice = node.choices[i];
        const bool alreadyShown = choice.hideWhenVisited &&
            !choice.action.setFlag.empty() &&
            qm.HasFlag(choice.action.setFlag);
        if (!alreadyShown && (!choice.hideWhenVisited || !choice.visited) &&
            CheckCondition(choice.condition, player, qm)) {
            visibleChoiceIndices.push_back(i);
        }
    }
    selectedChoice = 0;
}

void DialogueManager::EndDialogue() {
    active = false;
    activeTree = nullptr;
    currentNodeId = -1;
    visibleChoiceIndices.clear();
}

void DialogueManager::Update(float dt, Player& player, QuestManager& questManager) {
    float targetBar = active ? 1.0f : 0.0f;
    letterboxProgress += (targetBar - letterboxProgress) * (1.0f - expf(-10.0f * dt));

    if (!active || !activeTree) return;

    if (justStarted) {
        justStarted = false;
        return;
    }

    if (IsKeyPressed(KEY_ESCAPE)) {
        EndDialogue();
        return;
    }

    DialogueNode* node = FindNode(activeTree, currentNodeId);
    if (!node) {
        EndDialogue();
        return;
    }

    if (state == State::Speaking) {
        int totalChars = (int)node->text.size();
        if (visibleChars < totalChars) {
            visibleChars += textSpeed * dt;
            if (visibleChars > totalChars) visibleChars = (float)totalChars;
        }

        if (IsKeyPressed(KEY_E) || IsKeyPressed(KEY_SPACE) || IsKeyPressed(KEY_ENTER)) {
            if ((int)visibleChars < totalChars) {
                visibleChars = (float)totalChars;
            }
            else if (!node->choices.empty()) {
                BuildVisibleChoices(*node, player, questManager);
                if (visibleChoiceIndices.empty()) {
                    EndDialogue();
                }
                else {
                    state = State::Choosing;
                }
            }
            else if (node->nextNodeId != -1) {
                EnterNode(node->nextNodeId, player, questManager);
            }
            else {
                EndDialogue();
            }
        }
    }
    else if (state == State::Choosing) {
        int count = (int)visibleChoiceIndices.size();
        if (count == 0) {
            EndDialogue();
            return;
        }

        if (IsKeyPressed(KEY_W) || IsKeyPressed(KEY_UP)) {
            selectedChoice = (selectedChoice - 1 + count) % count;
        }
        if (IsKeyPressed(KEY_S) || IsKeyPressed(KEY_DOWN)) {
            selectedChoice = (selectedChoice + 1) % count;
        }

        if (IsKeyPressed(KEY_E) || IsKeyPressed(KEY_SPACE) || IsKeyPressed(KEY_ENTER)) {
            int realIndex = visibleChoiceIndices[selectedChoice];
            DialogueChoice chosen = node->choices[realIndex];
            node->choices[realIndex].visited = true;

            // Wykonanie akcji przypisanych do opcji
            if (!chosen.action.setFlag.empty()) {
                questManager.SetFlag(chosen.action.setFlag, true);
            }
            if (!chosen.action.triggerEvent.empty()) {
                questManager.TriggerEvent(chosen.action.triggerEvent, player);
            }
            if (chosen.action.startQuestId != -1) {
                questManager.StartQuest(chosen.action.startQuestId, player);
            }

            if (chosen.nextNodeId != -1) {
                EnterNode(chosen.nextNodeId, player, questManager);
            }
            else {
                EndDialogue();
            }
        }
    }
}

void DialogueManager::ApplyCamera(Camera2D& camera, Vector2 defaultTarget, float dt) const {
    float smooth = 1.0f - expf(-6.5f * dt);
    float targetZoom = active ? 1.95f : 1.5f;
    Vector2 targetPos = active ? focusPoint : defaultTarget;

    camera.zoom += (targetZoom - camera.zoom) * smooth;
    camera.target.x += (targetPos.x - camera.target.x) * smooth;
    camera.target.y += (targetPos.y - camera.target.y) * smooth;

    if (!active && fabsf(camera.zoom - 1.5f) < 0.005f) {
        camera.zoom = 1.5f;
        camera.target = { roundf(defaultTarget.x), roundf(defaultTarget.y) };
    }
}

void DialogueManager::DrawPromptLayout(
    const std::string& promptText,
    Vector2 screenPosition,
    bool isNew,
    int& outIconX,
    int& outIconY,
    float& outScale,
    Color& outTint
) const {
    const int fontSize = 20;
    const float scale = 3.0f;
    const int keySize = 38;
    const int iconSize = (int)(ICON_FRAME_SIZE * scale);
    const int textW = MeasureText(promptText.c_str(), fontSize);
    const int contentW = keySize + 8 + iconSize + 10 + textW;
    const int x = std::clamp((int)(screenPosition.x - contentW * 0.5f), 12, GetScreenWidth() - contentW - 40);
    const int y = std::clamp((int)(screenPosition.y - 64.0f), 12, GetScreenHeight() - 68);

    DrawRectangle(x - 14, y, contentW + 28, 56, Color{ 12, 14, 18, 215 });
    DrawRectangleLinesEx(
        { (float)(x - 14), (float)y, (float)(contentW + 28), 56.0f },
        1.0f,
        isNew ? Color{ 217, 155, 38, 120 } : Color{ 95, 98, 105, 150 }
    );

    const int keyX = x;
    const int keyY = y + 9;
    const Color keyBorder = isNew ? Color{ 217, 155, 38, 220 } : Color{ 105, 108, 116, 200 };
    const Color keyFace = isNew ? Color{ 43, 46, 53, 255 } : Color{ 34, 36, 41, 255 };
    const Color keyText = isNew ? Color{ 245, 201, 76, 255 } : Color{ 150, 152, 158, 255 };
    const Color contentTint = isNew ? WHITE : Color{ 145, 148, 155, 255 };
    const Color textTint = isNew ? Color{ 232, 226, 213, 255 } : Color{ 150, 152, 158, 255 };
    DrawRectangle(keyX, keyY + 2, keySize, keySize, Color{ 5, 6, 9, 255 });
    DrawRectangle(keyX, keyY, keySize, keySize, keyFace);
    DrawRectangleLinesEx({ (float)keyX, (float)keyY, (float)keySize, (float)keySize }, 2.0f, keyBorder);
    DrawText("E", keyX + 12, keyY + 7, 24, keyText);

    DrawText(promptText.c_str(), x + keySize + 8 + iconSize + 10, y + 18, fontSize, textTint);

    outIconX = x + keySize + 8;
    outIconY = y + 11;
    outScale = scale;
    outTint = contentTint;
}

void DialogueManager::DrawPrompt(const std::string& promptText, Vector2 screenPosition, DialogueIcon icon, bool isNew) const {
    if (active) return;

    int iconX = 0, iconY = 0;
    float scale = 3.0f;
    Color contentTint = WHITE;
    DrawPromptLayout(promptText, screenPosition, isNew, iconX, iconY, scale, contentTint);
    DrawIcon(icon, (float)iconX, (float)iconY, scale, contentTint);
}

void DialogueManager::DrawPrompt(const std::string& promptText, Vector2 screenPosition, Texture2D customIcon, bool isNew) const {
    if (active) return;

    int iconX = 0, iconY = 0;
    float scale = 3.0f;
    Color contentTint = WHITE;
    DrawPromptLayout(promptText, screenPosition, isNew, iconX, iconY, scale, contentTint);

    if (customIcon.id > 0) {
        float dstSize = ICON_FRAME_SIZE * scale;
        Rectangle src = { 0.0f, 0.0f, (float)customIcon.width, (float)customIcon.height };
        Rectangle dst = { (float)iconX, (float)iconY, dstSize, dstSize };
        DrawTexturePro(customIcon, src, dst, { 0.0f, 0.0f }, 0.0f, contentTint);
    }
}

bool DialogueManager::HasNewDialogue(int dialogueId, const Player& player, const QuestManager& questManager) const {
    auto it = dialogues.find(dialogueId);
    if (it == dialogues.end()) return false;

    const DialogueTree& tree = it->second;
    int startNode = tree.defaultStartNodeId;
    for (const ConditionalStart& conditionalStart : tree.conditionalStarts) {
        if (CheckCondition(conditionalStart.condition, player, questManager)) {
            startNode = conditionalStart.startNodeId;
            break;
        }
    }

    auto visitedIt = visitedStartNodes.find(dialogueId);
    if (visitedIt == visitedStartNodes.end() ||
        std::find(visitedIt->second.begin(), visitedIt->second.end(), startNode) == visitedIt->second.end()) {
        return true;
    }

    const DialogueNode* node = FindNode(&tree, startNode);
    if (!node) return false;

    auto knownDialogueIt = knownChoices.find(dialogueId);
    if (knownDialogueIt == knownChoices.end()) return true;

    for (const auto& [nodeId, knownChoiceIndices] : knownDialogueIt->second) {
        const DialogueNode* knownNode = FindNode(&tree, nodeId);
        if (!knownNode) continue;

        for (int i = 0; i < (int)knownNode->choices.size(); ++i) {
            if (CheckCondition(knownNode->choices[i].condition, player, questManager) &&
                std::find(knownChoiceIndices.begin(), knownChoiceIndices.end(), i) == knownChoiceIndices.end()) {
                return true;
            }
        }
    }

    return false;
}

void DialogueManager::Draw() const {
    int screenW = GetScreenWidth();
    int screenH = GetScreenHeight();

    // 1. Kinowe czarne pasy (letterbox)
    if (letterboxProgress > 0.01f) {
        int topBarH = (int)(68.0f * letterboxProgress);
        int bottomAreaH = (int)(250.0f * letterboxProgress);

        DrawRectangle(0, 0, screenW, topBarH, Color{ 10, 11, 15, 245 });
        DrawRectangle(0, topBarH, screenW, 2, Color{ 217, 155, 38, (unsigned char)(120 * letterboxProgress) });

        DrawRectangleGradientV(
            0, screenH - bottomAreaH,
            screenW, bottomAreaH,
            Color{ 10, 11, 15, 0 },
            Color{ 10, 11, 15, 245 }
        );
    }

    if (!active || !activeTree) return;

    const DialogueNode* node = FindNode(activeTree, currentNodeId);
    if (!node) return;

    int centerX = screenW / 2;

    // 2A. Tryb napisow
    if (state == State::Speaking) {
        int nameY = screenH - 175;
        int nameW = MeasureText(node->speakerName.c_str(), 22);
        DrawText(node->speakerName.c_str(), centerX - nameW / 2, nameY, 22, Color{ 217, 155, 38, 255 });
        DrawRectangle(centerX - 90, nameY + 28, 180, 1, Color{ 217, 155, 38, 130 });

        std::string shownText = node->text.substr(0, (int)visibleChars);
        DrawCenteredLines(shownText, centerX, nameY + 42, 26, Color{ 232, 226, 213, 255 });

        if ((int)visibleChars >= (int)node->text.size()) {
            const char* prompt = "[E]";
            int pW = MeasureText(prompt, 18);
            unsigned char alpha = (unsigned char)(150 + 105 * sinf((float)GetTime() * 5.0f));
            DrawText(prompt, centerX - pW / 2, screenH - 42, 18, Color{ 217, 155, 38, alpha });
        }
    }
    // 2B. Tryb wyboru gracza (tekst rozmowcy znika z ekranu)
    else if (state == State::Choosing) {
        int listWidth = 580;
        int startX = centerX - listWidth / 2;
        int rowHeight = 42;
        int totalH = (int)visibleChoiceIndices.size() * rowHeight;
        int startY = screenH - 52 - totalH;

        for (int i = 0; i < (int)visibleChoiceIndices.size(); ++i) {
            const DialogueChoice& choice = node->choices[visibleChoiceIndices[i]];
            int rowY = startY + i * rowHeight;
            bool isSelected = (i == selectedChoice);

            if (isSelected) {
                DrawRectangleGradientH(
                    startX - 24, rowY - 3,
                    listWidth + 48, 38,
                    Color{ 217, 155, 38, 45 },
                    Color{ 217, 155, 38, 0 }
                );
                DrawText(">", startX - 18, rowY + 4, 24, Color{ 245, 201, 76, 255 });
            }

            Color textColor;
            if (choice.isImportant) {
                textColor = isSelected ? Color{ 245, 201, 76, 255 } : Color{ 217, 155, 38, 225 };
            }
            else if (choice.visited) {
                textColor = isSelected ? Color{ 175, 178, 188, 255 } : Color{ 115, 118, 128, 255 };
            }
            else {
                textColor = isSelected ? Color{ 255, 252, 245, 255 } : Color{ 205, 200, 190, 255 };
            }

            // Pionowy pasek ikon 11x11 px (skala 3x = 33x33 px)
            DrawIcon(choice.icon, (float)(startX + 6), (float)rowY, 3.0f, choice.visited && !isSelected ? Fade(WHITE, 0.55f) : WHITE);
            DrawText(choice.label.c_str(), startX + 48, rowY + 4, 24, textColor);
        }
    }
}

bool DialogueManager::CheckCondition(const DialogueCondition& cond, const Player& player, const QuestManager& qm) const {
    if (cond.questId != -1) {
        if (qm.GetQuestState(cond.questId) != cond.questState) return false;
        if (cond.questStageId != -1 && qm.GetQuestStage(cond.questId) != cond.questStageId) return false;
    }
    if (!cond.requiredFlag.empty() && !qm.HasFlag(cond.requiredFlag)) {
        return false;
    }
    if (!cond.requiredItemId.empty() && !player.inventory.HasItem(cond.requiredItemId)) {
        return false;
    }
    if (!cond.forbiddenFlag.empty() && qm.HasFlag(cond.forbiddenFlag)) {
        return false;
    }
    return true;
}

DialogueNode* DialogueManager::FindNode(DialogueTree* tree, int nodeId) {
    if (!tree) return nullptr;
    for (DialogueNode& node : tree->nodes) {
        if (node.id == nodeId) return &node;
    }
    return nullptr;
}

const DialogueNode* DialogueManager::FindNode(const DialogueTree* tree, int nodeId) const {
    if (!tree) return nullptr;
    for (const DialogueNode& node : tree->nodes) {
        if (node.id == nodeId) return &node;
    }
    return nullptr;
}

void DialogueManager::DrawIcon(DialogueIcon icon, float x, float y, float scale, Color tint) const {
    int index = (int)icon;
    if (iconsTexture.id <= 0 || index < 0 || index >= 5) return;

    Rectangle src = {
        0.0f,
        (float)(index * ICON_FRAME_SIZE),
        (float)ICON_FRAME_SIZE,
        (float)ICON_FRAME_SIZE
    };
    Rectangle dst = {
        x,
        y,
        ICON_FRAME_SIZE * scale,
        ICON_FRAME_SIZE * scale
    };
    DrawTexturePro(iconsTexture, src, dst, { 0.0f, 0.0f }, 0.0f, tint);
}

void DialogueManager::DrawCenteredLines(const std::string& text, int centerX, int startY, int fontSize, Color color) const {
    std::stringstream ss(text);
    std::string line;
    int lineIdx = 0;

    while (std::getline(ss, line, '\n')) {
        int w = MeasureText(line.c_str(), fontSize);
        DrawText(line.c_str(), centerX - w / 2, startY + lineIdx * (fontSize + 8), fontSize, color);
        lineIdx++;
    }
}