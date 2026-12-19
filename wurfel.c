
#include <stdio.h>
#define SDL_MAIN_HANDLED
#include <SDL2/SDL.h>
#include <math.h>

#define FENSTER_BREITE 900
#define FENSTER_HOHE   600

#define FARBE_WEISS  0xFFFFFFFF
#define FARBE_BLAU   0x00008A
#define PUNKT_GROSSE 4

#define KOORDSYS_ABSTAND_X (FENSTER_BREITE / 2)
#define KOORDSYS_ABSTAND_Y (FENSTER_HOHE / 2)

// --------------------------------------------------------------------------
struct Punkt
{
    double x;
    double y;
    double z;
};

// --------------------------------------------------------------------------
void zeichne_punkt(SDL_Surface* flache, int x, int y)
{
    SDL_Rect viereck = {x, y, PUNKT_GROSSE, PUNKT_GROSSE};
    SDL_FillRect(flache, &viereck, FARBE_WEISS);
}

// --------------------------------------------------------------------------
void punkt_zeichnen_3D(SDL_Surface* flache, struct Punkt punkt_3d)
{
    double x_2d = punkt_3d.x + KOORDSYS_ABSTAND_X;
    double y_2d = punkt_3d.y + KOORDSYS_ABSTAND_Y;

    zeichne_punkt(flache, (int)x_2d, (int)y_2d);
}

// --------------------------------------------------------------------------
void alle_punkte_zeichnen_3D(
    SDL_Surface* flache,
    struct Punkt punkte[],
    int pkt_zahl)
{
    for (int i = 0; i < pkt_zahl; i++)
    {
        punkt_zeichnen_3D(flache, punkte[i]);
    }
}

// --------------------------------------------------------------------------
void wurfel_init(struct Punkt punkte[], int punktezahl)
{
    int punkte_per_linie = punktezahl / 12;
    int linie_lange = 200;
    int schritt_grosse = linie_lange / punkte_per_linie;

    // 1. Linie
    for (int i = 0; i < punkte_per_linie; i++)
    {
        punkte[i] = (struct Punkt){
            -linie_lange / 2 + i * schritt_grosse,
            -linie_lange / 2,
            linie_lange / 2
        };
    }

    // 2. Linie
    for (int i = 0; i < punkte_per_linie; i++)
    {
        punkte[i + punkte_per_linie] = (struct Punkt){
            -linie_lange / 2 + i * schritt_grosse,
            linie_lange / 2,
            linie_lange / 2
        };
    }

    // 3. Linie
    for (int i = 0; i < punkte_per_linie; i++)
    {
        punkte[i + 2 * punkte_per_linie] = (struct Punkt){
            -linie_lange / 2,
            -linie_lange / 2 + i * schritt_grosse,
            linie_lange / 2
        };
    }

    // 4. Linie
    for (int i = 0; i < punkte_per_linie; i++)
    {
        punkte[i + 3 * punkte_per_linie] = (struct Punkt){
            linie_lange / 2,
            -linie_lange / 2 + i * schritt_grosse,
            linie_lange / 2
        };
    }

    // 5. Linie
    for (int i = 0; i < punkte_per_linie; i++)
    {
        punkte[i + 4 * punkte_per_linie] = (struct Punkt){
            -linie_lange / 2 + i * schritt_grosse,
            -linie_lange / 2,
            -linie_lange / 2
        };
    }

    // 6. Linie
    for (int i = 0; i < punkte_per_linie; i++)
    {
        punkte[i + 5 * punkte_per_linie] = (struct Punkt){
            -linie_lange / 2 + i * schritt_grosse,
            linie_lange / 2,
            -linie_lange / 2
        };
    }

    // 7. Linie
    for (int i = 0; i < punkte_per_linie; i++)
    {
        punkte[i + 6 * punkte_per_linie] = (struct Punkt){
            -linie_lange / 2,
            -linie_lange / 2 + i * schritt_grosse,
            -linie_lange / 2
        };
    }

    // 8. Linie
    for (int i = 0; i < punkte_per_linie; i++)
    {
        punkte[i + 7 * punkte_per_linie] = (struct Punkt){
            linie_lange / 2,
            -linie_lange / 2 + i * schritt_grosse,
            -linie_lange / 2
        };
    }

    // 9. Linie
    for (int i = 0; i < punkte_per_linie; i++)
    {
        punkte[i + 8 * punkte_per_linie] = (struct Punkt){
            -linie_lange / 2,
            -linie_lange / 2,
            -linie_lange / 2 + i * schritt_grosse
        };
    }

    // 10. Linie
    for (int i = 0; i < punkte_per_linie; i++)
    {
        punkte[i + 9 * punkte_per_linie] = (struct Punkt){
            linie_lange / 2,
            -linie_lange / 2,
            -linie_lange / 2 + i * schritt_grosse
        };
    }

    // 11. Linie
    for (int i = 0; i < punkte_per_linie; i++)
    {
        punkte[i + 10 * punkte_per_linie] = (struct Punkt){
            linie_lange / 2,
            linie_lange / 2,
            -linie_lange / 2 + i * schritt_grosse
        };
    }

    // 12. Linie
    for (int i = 0; i < punkte_per_linie; i++)
    {
        punkte[i + 11 * punkte_per_linie] = (struct Punkt){
            -linie_lange / 2,
            linie_lange / 2,
            -linie_lange / 2 + i * schritt_grosse
        };
    }
}

// --------------------------------------------------------------------------
// Rotationsmatrix: Rz(alpha) * Ry(beta) * Rx(teta)
void rot_matrix_init( struct Punkt* pkt, struct Punkt startPkt, double alpha, double beta, double teta)
{
    double pkt_vektor[3] = 
    {
        startPkt.x,
        startPkt.y,
        startPkt.z
    };

    double erg_pkt_vektor[3] = {0, 0, 0};
    double rot_matrix_XYZ[3][3] =
    {
        {
            cos(alpha) * cos(beta),
            cos(alpha) * sin(beta) * sin(teta) - sin(alpha) * cos(teta),
            cos(alpha) * sin(beta) * cos(teta) + sin(alpha) * sin(teta)
        },
        {
            sin(alpha) * cos(beta),
            sin(alpha) * sin(beta) * sin(teta) + cos(alpha) * cos(teta),
            sin(alpha) * sin(beta) * cos(teta) - cos(alpha) * sin(teta)
        },
        {
            -sin(beta),
            cos(beta) * sin(teta),
            cos(beta) * cos(teta)
        }
    };

    for (int i = 0; i < 3; i++)
    {
        double mx_prod = 0;

        for (int j = 0; j < 3; j++)
            mx_prod += rot_matrix_XYZ[i][j] * pkt_vektor[j];

        erg_pkt_vektor[i] = mx_prod;
    }

    pkt->x = erg_pkt_vektor[0];
    pkt->y = erg_pkt_vektor[1];
    pkt->z = erg_pkt_vektor[2];
}

// --------------------------------------------------------------------------
int main(void)
{
    SDL_Init(SDL_INIT_VIDEO);

    SDL_Window* fenster = SDL_CreateWindow( "3D Wuerfel - Z-Rotation", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, FENSTER_BREITE, FENSTER_HOHE, 0);

    if (fenster == NULL)
    {
        printf("Fehler beim Erstellen des Fensters: %s\n", SDL_GetError());
        SDL_Quit();
        return 1;
    }

    SDL_Surface* flache = SDL_GetWindowSurface(fenster);
    SDL_Rect schwarz_bildschirm = { 0, 0, FENSTER_BREITE, FENSTER_HOHE };

    double winkel_alpha = 45.0 * M_PI / 180.0;
    double winkel_beta  = 32;
    double winkel_teta  = 45;
    int punktezahl = 1200;
    struct Punkt punkte[punktezahl];
    struct Punkt punkte_orig[punktezahl];

    // Originalkoordinaten des Würfels erzeugen
    wurfel_init(punkte_orig, punktezahl);

    SDL_Event ereignis;
    int sim_start = 1;

    while (sim_start)
    {
        while (SDL_PollEvent(&ereignis))
        {
            if (ereignis.type == SDL_QUIT)
                sim_start = 0;
        }

         // Hintergrund löschen
        SDL_FillRect( flache, &schwarz_bildschirm,  FARBE_BLAU);

        for (int i = 0; i < punktezahl; i++)
            rot_matrix_init( &punkte[i], punkte_orig[i], winkel_alpha, winkel_beta, winkel_teta);

        winkel_beta  += 0.05;

        alle_punkte_zeichnen_3D( flache,  punkte,  punktezahl );

        SDL_UpdateWindowSurface(fenster);
        SDL_Delay(50);
    }
    return 0;
}