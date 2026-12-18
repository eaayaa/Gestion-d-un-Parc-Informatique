#include "EquipementReseau.h"

#include <iomanip>
#include <iostream>
#include <stdexcept>

void EquipementReseau::validerParametres(int nbPorts,
                                         double debitGbps,
                                         const std::string& adresseIP) {
    if (nbPorts <= 0) {
        throw std::invalid_argument("Le nombre de ports doit etre strictement positif.");
    }
    if (debitGbps <= 0.0) {
        throw std::invalid_argument("Le debit maximal doit etre strictement positif.");
    }
    if (adresseIP.empty() || adresseIP.find_first_not_of(" \t\n\r") == std::string::npos) {
        throw std::invalid_argument("L'adresse IP d'administration ne peut pas etre vide.");
    }
}

EquipementReseau::EquipementReseau(const std::string& numeroSerie,
                                   const std::string& marque,
                                   const std::string& modele,
                                   int anneeAcquisition,
                                   double prixAchat,
                                   int nbPorts,
                                   double debitGbps,
                                   const std::string& adresseIP)
    : Equipement(numeroSerie, marque, modele, anneeAcquisition, prixAchat),
      nbPorts(nbPorts),
      debitGbps(debitGbps),
      adresseIP(adresseIP) {
    validerParametres(nbPorts, debitGbps, adresseIP);
}

int EquipementReseau::getNbPorts() const {
    return nbPorts;
}

double EquipementReseau::getDebitGbps() const {
    return debitGbps;
}

const std::string& EquipementReseau::getAdresseIP() const {
    return adresseIP;
}

std::string EquipementReseau::getCategorie() const {
    return "Equipement reseau";
}

double EquipementReseau::calculerCoutMaintenance() const {
    if (getEtat() == EtatEquipement::HORS_SERVICE) {
        return 0.0;
    }
    double coutBase = getPrixAchat() * 0.07;
    if (debitGbps >= 10.0) {
        coutBase += static_cast<double>(nbPorts) * 5.0;
    }
    return coutBase;
}

void EquipementReseau::afficherInfos() const {
    Equipement::afficherInfos();
    const std::ios_base::fmtflags anciensFlags = std::cout.flags();
    const std::streamsize anciennePrecision = std::cout.precision();

    std::cout << "  Details: Ports=" << nbPorts
              << " | Debit=" << std::fixed << std::setprecision(1) << debitGbps << " Gbps"
              << " | IP Admin=" << adresseIP << "\n";

    std::cout.flags(anciensFlags);
    std::cout.precision(anciennePrecision);
}
