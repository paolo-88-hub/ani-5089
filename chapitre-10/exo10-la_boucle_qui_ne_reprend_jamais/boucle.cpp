#include <iostream>

struct EtatTrame {
    int numero;
    bool shouldRender;
};

void pomperEvenements() {
    // Le runtime peut signaler ici les changements d'etat de la session.
}

EtatTrame attendreTrame(int numero) {
    // La pause du casque couvre les trames 8 a 12.
    return {numero, numero < 8 || numero > 12};
}

void commencerTrame() {
    // Debut de trame transmis au runtime.
}

void synchroniserActions() {
    // Les actions sont lues une fois pour cette trame.
}

void rendreScene() {
    // Localiser les vues, emprunter les images, rendre puis les liberer.
}

void finirTrame() {
    // La fin est requise meme quand aucune scene n'a ete rendue.
}

int main() {
    for (int numero = 1; numero <= 20; ++numero) {
        pomperEvenements();
        const EtatTrame trame = attendreTrame(numero);
        commencerTrame();
        synchroniserActions();

        if (trame.shouldRender) {
            rendreScene();
        }

        // Toujours terminer la trame, y compris pendant la pause (8 a 12).
        finirTrame();
    }

    return 0;
}

/* Version fautive observee pendant l'experience :

        if (trame.shouldRender) {
            rendreScene();
            finirTrame(); // Oubliee quand shouldRender vaut false.
        }

   A la trame 8, WaitFrame suivant reste bloque car BeginFrame n'a pas eu
   son EndFrame. Les trames suivantes ne sont donc jamais commencees.
*/
