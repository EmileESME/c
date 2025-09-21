#include <stdio.h>

int main(void) {
    int heading   = 46;     // cap
    int speed     = 104;    // vitesse indiquée
    int altitude  = 5180;   // altitude
    int vs        = 0;
    int pitch     = 0;
    int roll      = 0;
    int tas       = 114;
    float qnh     = 29.92f;

    const int NUM_LINES = 9;   // doit être impair pour avoir un vrai centre
    const int SPD_STEP  = 10;
    const int ALT_STEP  = 30;

    // Échelle heading centrée sur heading (arrondie à 10)
    int hdg_start = ((heading + 360) / 10) * 10 - 20;
    while (hdg_start < 0) hdg_start += 360;
    int hdg_end = hdg_start + 50;

    // Échelles calculées de façon claire
    int spd_top = speed + 4 * SPD_STEP;
    int alt_top = altitude + 4 * ALT_STEP;

    int center = NUM_LINES / 2; // ex: 9 -> center = 4

    // Header
    printf("+------------------------------------------------------------------------------+\n");
    printf("|                       EFIS - PRIMARY FLIGHT DISPLAY                          |\n");
    printf("+------------------------------------------------------------------------------+\n");

    // Ligne graduations heading
    printf("|");
    for (int hdg = hdg_start; hdg <= hdg_end; hdg += 10) {
        printf("   %03d", (hdg + 360) % 360);
    }
    printf("                      |\n");

    // Ligne des barres heading
    printf("|");
    for (int hdg = hdg_start; hdg <= hdg_end; hdg += 10) {
        printf("      |");
    }
    printf("                      |\n");

    // Ligne affichage heading
    printf("|                                 HDG:%03d                                      |\n", heading);

    printf("+------------------------------------------------------------------------------+\n");
    printf("| SPD (kts)                   ATTITUDE / HORIZON                   ALT (ft) VS |\n");
    printf("|------------------------------------------------------------------------------|\n");

    // Corps avec horizon centré dynamiquement
    for (int i = 0; i < NUM_LINES; i++) {
        int spd_val = spd_top - i * SPD_STEP;
        int alt_val = alt_top - i * ALT_STEP;

        char spd_marker = (spd_val == speed) ? '>' : ' ';
        char alt_marker = (alt_val == altitude) ? '<' : ' ';

        // Colonne vitesse
        printf("| %3d%c|", spd_val, spd_marker);

        // Zone horizon : trois lignes relatives au centre (ex : centre-2, centre, centre+2)
        if (i == center - 2) {
            printf("     -------- +10 deg ------------------------------           ");
        } else if (i == center) {
            printf("     --------  0 deg -------------( o )------------            ");
        } else if (i == center + 2) {
            printf("     -------- -10 deg ------------------------------           ");
        } else {
            printf("                                                              ");
        }

        // Colonne altitude
        printf("|  %4d %c|\n", alt_val, alt_marker);
    }

    printf("+------------------------------------------------------------------------------+\n");
    return 0;
}

