#include "Serveur.h"

#include <iomanip>
#include <iostream>
#include <stdexcept>

void Serveur::validerParametres(int nbCoeurs, double stockageTo) {
    if (nbCoeurs <= 0) {
        throw std::invalid_argument("Le nombre de coeurs CPU doit etre strictement positif.");
    }
    if (stockageTo <= 0.0) {
        throw std::invalid_argument("La capacite de stockage doit etre strictement positive.");
    }
}

Serveur::Serveur(const std::string& numeroSerie,
                 const std::string& marque,
                 const std::string& modele,
                 int anneeAcquisition,
                 double prixAchat,
                 int nbCoeurs,
                 double stockageTo,
                 bool estVirtualise)
    : Equipement(numeroSerie, marque, modele, anneeAcquisition, prixAchat),
      nbCoeurs(nbCoeurs),
      stockageTo(stockageTo),
      estVirtualise(estVirtualise) {
    validerParametres(nbCoeurs, stockageTo);
}

int Serveur::getNbCoeurs() const {
    return nbCoeurs;
}

double Serveur::getStockageTo() const {
    return stockageTo;
}

bool Serveur::getEstVirtualise() const {
    return estVirtualise;
}

std::string Serveur::getCategorie() const {
    return "Serveur";
}

double Serveur::calculerCoutMaintenance() const {
    if (getEtat() == EtatEquipement::HORS_SERVICE) {
        return 0.0;
    }
    double coutBase = getPrixAchat() * 0.10;
    if (nbCoeurs > 16) {
        coutBase += static_cast<double>(nbCoeurs - 16) * 15.0;
    }
    return coutBase;
}

void Serveur::afficherInfos() const {
    Equipement::afficherInfos();
    const std::ios_base::fmtflags anciensFlags = std::cout.flags();
    const std::streamsize anciennePrecision = std::cout.precision();

    std::cout << "  Details: CPU=" << nbCoeurs << " coeurs"
              << " | Stockage=" << std::fixed << std::setprecision(1) << stockageTo << " To"
              << " | Virtualise=" << (estVirtualise ? "Oui" : "Non") << "\n";

    std::cout.flags(anciensFlags);
    std::cout.precision(anciennePrecision);
}
