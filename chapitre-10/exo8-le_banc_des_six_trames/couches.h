#ifndef COUCHES_H
#define COUCHES_H

enum class Espace {
    Stage,
    Local
};

struct Vue {
    int angleTeteDegres;
};

struct CoucheProjection {
    Espace espace;
    Vue vueGauche;
    Vue vueDroite;
    int indexImage;
};

#endif
