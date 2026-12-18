#include "ParcInformatique.h"

#include <iostream>

bool ParcInformatique::ajouterEquipement(std::unique_ptr<Equipement> equipement) {
    if (!equipement) {
        return false;
    }
    if (rechercherParNumeroSerie(equipement->getNumeroSerie()) != nullptr) {
        return false;
    }
    equipements.push_back(std::move(equipement));
    return true;
}

Equipement* ParcInformatique::rechercherParId(int id) const {
    for (const auto& eq : equipements) {
        if (eq->getId() == id) {
            return eq.get();
        }
    }
    return nullptr;
}

Equipement* ParcInformatique::rechercherParNumeroSerie(const std::string& sn) const {
    for (const auto& eq : equipements) {
        if (eq->getNumeroSerie() == sn) {
            return eq.get();
        }
    }
    return nullptr;
}

bool ParcInformatique::supprimerEquipement(int id) {
    for (auto it = equipements.begin(); it != equipements.end(); ++it) {
        if ((*it)->getId() == id) {
            equipements.erase(it);
            return true;
        }
    }
    return false;
}

void ParcInformatique::afficherInventaire() const {
    if (equipements.empty()) {
        std::cout << "(Aucun equipement enregistre dans le parc.)\n";
        return;
    }

    for (std::size_t i = 0; i < equipements.size(); ++i) {
        equipements[i]->afficherInfos();
        if (i + 1 < equipements.size()) {
            std::cout << "--------------------------------------------------------------------------------\n";
        }
    }
}

void ParcInformatique::afficherParEtat(EtatEquipement etat) const {
    std::size_t compteur = 0;
    for (const auto& eq : equipements) {
        if (eq->getEtat() == etat) {
            if (compteur > 0) {
                std::cout << "--------------------------------------------------------------------------------\n";
            }
            eq->afficherInfos();
            ++compteur;
        }
    }
    if (compteur == 0) {
        std::cout << "(Aucun equipement dans l'etat '" << etatToString(etat) << "'.)\n";
    }
}

double ParcInformatique::calculerCoutTotalAcquisition() const {
    double total = 0.0;
    for (const auto& eq : equipements) {
        total += eq->getPrixAchat();
    }
    return total;
}

double ParcInformatique::calculerCoutTotalMaintenance() const {
    double total = 0.0;
    for (const auto& eq : equipements) {
        total += eq->calculerCoutMaintenance();
    }
    return total;
}

std::size_t ParcInformatique::getNombreEquipements() const {
    return equipements.size();
}
