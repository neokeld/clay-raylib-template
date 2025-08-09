#include "clay/clay.h"
#include <stdlib.h>

const int FONT_ID_BODY_16 = 0;
const int FONT_PANEL_TITLE_SIZE = 24;
const int FONT_PANEL_TEXT_SIZE = 18;

Clay_Color TEXT_PRIMARY      = { 255, 255, 255, 255 };
Clay_Color TEXT_SECONDARY    = { 142, 142, 147, 255 };

void RenderDropdownMenuItem(Clay_String text) {
    CLAY({.layout = { .padding = CLAY_PADDING_ALL(16)}}) {
        CLAY_TEXT(text, CLAY_TEXT_CONFIG({
            .fontId = FONT_ID_BODY_16,
            .fontSize = 16,
            .textColor = TEXT_PRIMARY
        }));
    }
}

typedef struct {
    Clay_String title;
} Document;

typedef struct {
    Document *documents;
    uint32_t length;
} DocumentArray;

Document documentsRaw[2];

DocumentArray documents = {
    .length = 2,
    .documents = documentsRaw
};

typedef struct {
    intptr_t offset;
    intptr_t memory;
} ClayRaylibExample_Arena;

typedef struct {
    int32_t selectedDocumentIndex;
    float yOffset;
    ClayRaylibExample_Arena frameArena;
} ClayRaylibExample_Data;

typedef struct {
    int32_t requestedDocumentIndex;
    int32_t* selectedDocumentIndex;
} SidebarClickData;

void HandleSidebarInteraction(
    Clay_ElementId elementId,
    Clay_PointerData pointerData,
    intptr_t userData
) {
    SidebarClickData *clickData = (SidebarClickData*)userData;
    // If this button was clicked
    if (pointerData.state == CLAY_POINTER_DATA_PRESSED_THIS_FRAME) {
        if (clickData->requestedDocumentIndex >= 0 && clickData->requestedDocumentIndex < documents.length) {
            // Select the corresponding document
            *clickData->selectedDocumentIndex = clickData->requestedDocumentIndex;
        }
    }
}

ClayRaylibExample_Data ClayRaylibExample_Initialize() {
    documents.documents[0] = (Document){ .title = CLAY_STRING("Self-Knowledge") };
    documents.documents[1] = (Document){ .title = CLAY_STRING("Freedom") };

    ClayRaylibExample_Data data = {
        .frameArena = { .memory = (intptr_t)malloc(1024) }
    };
    return data;
}

Clay_RenderCommandArray ClayRaylibExample_CreateLayout(ClayRaylibExample_Data *data) {
    data->frameArena.offset = 0;

    Clay_BeginLayout();

    Clay_Sizing layoutExpand = {
        .width = CLAY_SIZING_GROW(0),
        .height = CLAY_SIZING_GROW(0)
    };

    // Theme
    Clay_Color BACKGROUND        = { 18, 18, 18, 255 };  // très sombre
    Clay_Color PANEL             = { 28, 28, 30, 255 };
    Clay_Color ACCENT            = { 0, 128, 255, 255 }; // bleu
    Clay_Color ACCENT_HOVER      = { 0, 128, 200, 255 }; // bleu clair
    Clay_Color BUTTON_DEFAULT    = { 44, 44, 46, 255 };
    Clay_Color BUTTON_SELECTED   = ACCENT;
    Clay_Color TITLE             = TEXT_PRIMARY;
    Clay_Color BORDER            = { 58, 58, 60, 255 };

    // Build UI here
    CLAY({ .id = CLAY_ID("OuterContainer"),
        .backgroundColor = BACKGROUND,
        .layout = {
            .sizing = layoutExpand,
            .padding = CLAY_PADDING_ALL(16),
            .childGap = 16
        }
    }) {
            CLAY({
                .id = CLAY_ID("Sidebar"),
                .backgroundColor = PANEL,
                .layout = {
                    .layoutDirection = CLAY_TOP_TO_BOTTOM,
                    .padding = CLAY_PADDING_ALL(16),
                    .childGap = 8,
                    .sizing = {
                        .width = CLAY_SIZING_FIXED(250),
                        .height = CLAY_SIZING_GROW(0)
                    }
                }
            }) {
                for (int i = 0; i < documents.length; i++) {
                    Document document = documents.documents[i];
                    Clay_LayoutConfig sidebarButtonLayout = {
                        .sizing = { .width = CLAY_SIZING_GROW(0) },
                        .padding = CLAY_PADDING_ALL(16)
                    };

                    if (i == data->selectedDocumentIndex) {
                        CLAY({
                            .layout = sidebarButtonLayout,
                            .backgroundColor = BUTTON_SELECTED,
                            .cornerRadius = CLAY_CORNER_RADIUS(8)
                        }) {
                            CLAY_TEXT(document.title, CLAY_TEXT_CONFIG({
                                .fontId = FONT_ID_BODY_16,
                                .fontSize = 20,
                                .textColor = TEXT_PRIMARY
                            }));
                        }
                    } else {
                        SidebarClickData *clickData = (SidebarClickData *)(data->frameArena.memory + data->frameArena.offset);
                        *clickData = (SidebarClickData) { .requestedDocumentIndex = i, .selectedDocumentIndex = &data->selectedDocumentIndex };
                        data->frameArena.offset += sizeof(SidebarClickData);
                        CLAY({ .layout = sidebarButtonLayout, .backgroundColor = Clay_Hovered() ? ACCENT_HOVER : BUTTON_DEFAULT, .cornerRadius = CLAY_CORNER_RADIUS(8) }) {
                            Clay_OnHover(HandleSidebarInteraction, (intptr_t)clickData);
                            CLAY_TEXT(document.title, CLAY_TEXT_CONFIG({
                                .fontId = FONT_ID_BODY_16,
                                .fontSize = 20,
                                .textColor = TEXT_PRIMARY
                            }));
                        }
                    }
                }
            }

            CLAY({ .id = CLAY_ID("MainContent"),
                .backgroundColor = PANEL,
                .clip = { .vertical = true, .childOffset = Clay_GetScrollOffset() },
                .layout = {
                    .layoutDirection = CLAY_TOP_TO_BOTTOM,
                    .childGap = 16,
                    .padding = CLAY_PADDING_ALL(16),
                    .sizing = layoutExpand
                }
            }) {
                // Child elements go inside braces
                Document selectedDocument = documents.documents[data->selectedDocumentIndex];
                CLAY_TEXT(selectedDocument.title, CLAY_TEXT_CONFIG({
                    .fontId = FONT_ID_BODY_16,
                    .fontSize = FONT_PANEL_TITLE_SIZE,
                    .textColor = TEXT_PRIMARY
                }));
                // Page 1
                if(data->selectedDocumentIndex == 0) {
                    CLAY_TEXT(CLAY_STRING("Michel de Montaigne, one of the great thinkers of the French Renaissance, believed that true wisdom begins with knowing oneself. In his Essays, he did not seek to teach others, but to explore his own thoughts, habits, and contradictions. \"I am myself the matter of my book,\" he wrote, making his reflections deeply personal and universally human.""\n""\n""Montaigne did not pretend to be perfect. He embraced his flaws, his changing moods, and his inconsistencies. For him, the human being is not a fixed essence but a fluid experience. We are not machines of logic, but creatures of feeling, memory, and habit. This honest approach to self-examination makes his work timeless.""\n""\n""He distrusted rigid systems and absolute truths. Instead, he favored doubt, moderation, and curiosity. Montaigne believed that experience teaches more than theory, and that wisdom grows from living, not from preaching. He questioned everything, including himself, and encouraged others to do the same.""\n""\n"), CLAY_TEXT_CONFIG({
                        .fontId = FONT_ID_BODY_16,
                        .fontSize = FONT_PANEL_TEXT_SIZE,
                        .textColor = TEXT_PRIMARY
                    }));
                    CLAY({ .id = CLAY_ID("ButtonBar"),
                        .layout = {
                            .sizing = {
                                .height = CLAY_SIZING_FIXED(60),
                                .width = CLAY_SIZING_GROW(0)
                            },
                            .padding = { 16, 16, 0, 0 },
                            .childGap = 16,
                            .childAlignment = {
                                .y = CLAY_ALIGN_Y_CENTER
                            }
                        },
                        .backgroundColor = BORDER,
                        .cornerRadius = CLAY_CORNER_RADIUS(8)
                    }) {
                        // Header buttons go here
                        CLAY({ .layout = { .sizing = { CLAY_SIZING_GROW(0) }}}) {}
                        CLAY({ .id = CLAY_ID("FileButton"),
                            .layout = { .padding = { 16, 16, 8, 8 }},
                            .backgroundColor = ACCENT,
                            .cornerRadius = CLAY_CORNER_RADIUS(5)
                        }) {
                            CLAY_TEXT(CLAY_STRING("Select 1"), CLAY_TEXT_CONFIG({
                                .fontId = FONT_ID_BODY_16,
                                .fontSize = 16,
                                .textColor = TEXT_PRIMARY
                            }));

                            bool fileMenuVisible =
                                Clay_PointerOver(Clay_GetElementId(CLAY_STRING("FileButton")))
                                ||
                                Clay_PointerOver(Clay_GetElementId(CLAY_STRING("FileMenu")));

                            if (fileMenuVisible) { // Below has been changed slightly to fix the small bug where the menu would dismiss when mousing over the top gap
                                CLAY({ .id = CLAY_ID("FileMenu"),
                                    .floating = {
                                        .attachTo = CLAY_ATTACH_TO_PARENT,
                                        .attachPoints = {
                                            .parent = CLAY_ATTACH_POINT_LEFT_BOTTOM
                                        },
                                    },
                                    .layout = {
                                        .padding = {0, 0, 8, 8 }
                                    }
                                }) {
                                    CLAY({
                                        .layout = {
                                            .layoutDirection = CLAY_TOP_TO_BOTTOM,
                                            .sizing = {
                                                    .width = CLAY_SIZING_FIXED(200)
                                            },
                                        },
                                        .backgroundColor = {40, 40, 40, 255 },
                                        .cornerRadius = CLAY_CORNER_RADIUS(8)
                                    }) {
                                        // Render dropdown items here
                                        RenderDropdownMenuItem(CLAY_STRING("Example 1"));
                                        RenderDropdownMenuItem(CLAY_STRING("Example 2"));
                                        RenderDropdownMenuItem(CLAY_STRING("Example 3"));
                                    }
                                }
                            }
                        }
                        CLAY({
                            .layout = { .padding = { 16, 16, 8, 8 }},
                            .backgroundColor = BUTTON_DEFAULT,
                            .cornerRadius = CLAY_CORNER_RADIUS(5)
                        }) {
                            CLAY_TEXT(CLAY_STRING("Button 1"), CLAY_TEXT_CONFIG({
                                .fontId = FONT_ID_BODY_16,
                                .fontSize = 16,
                                .textColor = TEXT_PRIMARY
                            }));
                        }
                        CLAY({ .layout = { .sizing = { CLAY_SIZING_GROW(0) }}}) {}
                    }
                    CLAY_TEXT(CLAY_STRING("In a world full of noise and certainty, Montaigne's voice is calm and reflective. He invites us to slow down, to observe, and to accept our humanity. His philosophy is not about control, but about understanding. It is not about conquering the self, but about befriending it.""\n""\n""To read Montaigne is to enter a quiet conversation with a thoughtful mind. It is to learn that self-knowledge is not a destination, but a lifelong journey. And in that journey, we find not only ourselves, but the shared condition of all human beings."), CLAY_TEXT_CONFIG({
                        .fontId = FONT_ID_BODY_16,
                        .fontSize = FONT_PANEL_TEXT_SIZE,
                        .textColor = TEXT_PRIMARY
                    }));
                }
                // Page 2
                if(data->selectedDocumentIndex == 1) {
                    CLAY_TEXT(CLAY_STRING("In his Discourse on Voluntary Servitude, Etienne de La Boetie asks a powerful question: why do people obey rulers who oppress them? His answer is simple and unsettling - because they choose to. Tyranny survives not only through force, but through habit and submission.""\n""\n""La Boetie believed that freedom is natural, but it fades when people forget its value. He did not call for violence, but for awareness. If people simply stop serving, the tyrant loses power. Freedom, he argued, begins with a quiet refusal - a decision to no longer obey without question."), CLAY_TEXT_CONFIG({
                        .fontId = FONT_ID_BODY_16,
                        .fontSize = FONT_PANEL_TEXT_SIZE,
                        .textColor = TEXT_PRIMARY
                    }));
                }
            } // end MainContent
    } // end OuterContainer

    Clay_RenderCommandArray renderCommands = Clay_EndLayout();
    for (int32_t i = 0; i < renderCommands.length; i++) {
        Clay_RenderCommandArray_Get(&renderCommands, i)->boundingBox.y += data->yOffset;
    }
    return renderCommands;
}
