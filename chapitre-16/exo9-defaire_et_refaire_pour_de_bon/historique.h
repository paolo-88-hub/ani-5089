#ifndef HISTORIQUE_H
#define HISTORIQUE_H

#include <cstddef>
#include <cstdint>
#include <utility>
#include <vector>

struct EtatLieu {
    std::vector<std::int64_t> elements;
};

struct Commande {
    EtatLieu avant;
    EtatLieu apres;
};

class Historique {
public:
    void Poser(std::int64_t element) {
        defaites_.clear();
        EtatLieu avant = lieu_;
        lieu_.elements.push_back(element);
        Enregistrer(std::move(avant));
    }

    bool Annuler() {
        if (faites_.empty()) return false;
        Commande commande = std::move(faites_.back());
        faites_.pop_back();
        lieu_ = commande.avant;
        defaites_.push_back(std::move(commande));
        return true;
    }

    bool Refaire() {
        if (defaites_.empty()) return false;
        Commande commande = std::move(defaites_.back());
        defaites_.pop_back();
        lieu_ = commande.apres;
        faites_.push_back(std::move(commande));
        return true;
    }

    void ViderRefaire() { defaites_.clear(); }

    const EtatLieu& Lieu() const { return lieu_; }
    std::size_t Faites() const { return faites_.size(); }
    std::size_t Defaites() const { return defaites_.size(); }

private:
    void Enregistrer(EtatLieu avant) {
        faites_.push_back(Commande{std::move(avant), lieu_});
    }

    EtatLieu lieu_;
    std::vector<Commande> faites_;
    std::vector<Commande> defaites_;
};

#endif
