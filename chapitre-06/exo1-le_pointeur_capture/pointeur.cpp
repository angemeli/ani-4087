#include "../include/pointeur.hpp"
#include "NKEvent/NkKeyboardEvent.h"
#include "NKEvent/NkWindowEvent.h"

namespace nkentseu {
    bool isHidden = false; // Booléen drapeau qui suit l'état du pointeur (affiché/masqué)

    // Fonction qui masque le pointeur
    void hidePointer(NkWindow &window) {
        if (!isHidden) {
            window.ShowMouse(false);
            window.CaptureMouse(true);
            window.ClipMouseToClient(true);
            isHidden = true;
        }
    }

    // Fonction qui rend le pointeur
    void renderPointer(NkWindow &window) {
        if (isHidden) {
            window.ShowMouse(true);
            window.CaptureMouse(false);
            window.ClipMouseToClient(false);
            isHidden = false;
        }
    }

    void closePointer(NkWindow &window) {
        renderPointer(window);
    }

    // Gestion des évènements liés à l'affichage/masquage du pointeur
    void ptrEventManager(NkWindow &window, NkEvent *ev) {
        if (ev == nullptr) {
            return;
        }

        if (auto button = ev->As<NkKeyPressEvent>()) {
            // On rend le pointeur à l'appui de la touche echap
            if (button->GetKey() == NkKey::NK_ESCAPE) {
                renderPointer(window);
            }
            
            // On masque le pointeur à l'appui de la touche H
            else if (button->GetKey() == NkKey::NK_H) {
                hidePointer(window);
            }
        }

        if (ev->As<NkWindowCloseEvent>()) {
            closePointer(window);
        }
    }
}