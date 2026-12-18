#include "PosteTravail.h"

#include <iostream>
#include <stdexcept>

void PosteTravail::validerParametres(const std::string& os,
                                     int ramGo,
                                     const std::string& utilisateur) {
    if (os.empty() || os.find_first_not_of(" \t\n\r") == std::string::npos) {
        throw std::invalid_argument("Le systeme d'exploitation (os) ne peut pas etre vide.");
    }
    if (ramGo <= 0) {
        throw std::invalid_argument("La quantite de RAM doit etre strictement positive.");
    }
    if (utilisateur.empty() || utilisateur.find_first_not_of(" \t\n\r") == std::string::npos) {
        throw std::invalid_argument("Le nom de l'utilisateur ne peut pas etre vide.");
    }
}

PosteTravail::PosteTravail(const std::string& numeroSerie,
                           const std::string& marque,
                           const std::string& modele,
                           int anneeAcquisition,
                           double prixAchat,
                           const std::string& os,
                           int ramGo,
                           const std::string& utilisateur)
    : Equipement(numeroSerie, marque, modele, anneeAcquisition, prixAchat),
      os(os),
      ramGo(ramGo),
      utilisateur(utilisateur) {
    validerParametres(os, ramGo, utilisateur);
}

const std::string& PosteTravail::getOs() const {
    return os;
}

int PosteTravail::getRamGo() const {
    return ramGo;
}

const std::string& PosteTravail::getUtilisateur() const {
    return utilisateur;
}

void PosteTravail::affecterUtilisateur(const std::string& nom) {
    if (nom.empty() || nom.find_first_not_of(" \t\n\r") == std::string::npos) {
        throw std::invalid_argument("Le nom de l'utilisateur affecte ne peut pas etre vide.");
    }
    utilisateur = nom;
}

std::string PosteTravail::getCategorie() const {
    return "Poste de travail";
}

double PosteTravail::calculerCoutMaintenance() const {
    if (getEtat() == EtatEquipement::HORS_SERVICE) {
        return 0.0;
    }
    double coutBase = getPrixAchat() * 0.05;
    if (ramGo > 32) {
        coutBase += 25.0;
    }
    return coutBase;
}

void PosteTravail::afficherInfos() const {
    Equipement::afficherInfos();
    std::cout << "  Details: OS=" << os
              << " | RAM=" << ramGo << " Go"
              << " | Utilisateur=" << utilisateur << "\n";
}
