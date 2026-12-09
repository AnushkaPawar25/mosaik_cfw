/* Salvaschermo con le immagini dei giochi: zoom lento in diagonale ("Ken Burns").
   Data l'immagine (iw×ih), lo schermo (sw×sh) e l'avanzamento k (0..1), dice quale parte
   dell'immagine prendere (src) e dove disegnarla (x, y, w, h). Separato da launcher.c per la
   prova in m2/test-ui.sh. */
#pragma once
#include <SDL.h>
#include <stdbool.h>

typedef struct { SDL_Rect src; float x, y, w, h; } saver_geom_t;

/* Il ritaglio dell'immagine si calcola una volta per le proporzioni dello schermo e resta fisso;
   lo zoom e lo spostamento stanno tutti nella destinazione, in virgola mobile (SDL_RenderCopyF).
   Prima larghezza, altezza e ritaglio si arrotondavano ognuno per sé a ogni fotogramma: la parte
   mostrata saltava avanti e indietro di un pixel dell'immagine, 4-6 pixel dello schermo (Air X). */
static inline saver_geom_t saver_geom(int iw, int ih, int sw, int sh, double k, bool right) {
    saver_geom_t g;
    g.src = (SDL_Rect){ 0, 0, iw, ih };
    if ((double)iw * sh > (double)ih * sw) {
        g.src.w = (int)((double)ih * sw / sh + 0.5);
        g.src.x = (iw - g.src.w) / 2;
    } else {
        g.src.h = (int)((double)iw * sh / sw + 0.5);
        g.src.y = (ih - g.src.h) / 4;   /* volantini e immagini verticali: meglio tenere la parte alta */
    }
    double z = 1.0 + 0.10 * k;
    g.w = (float)(sw * z);
    g.h = (float)(sh * z);
    g.x = (float)(-(sw * z - sw) * (right ? k : 1 - k));
    g.y = (float)(-(sh * z - sh) * 0.5);
    return g;
}
