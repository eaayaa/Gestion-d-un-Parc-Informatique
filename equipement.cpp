
#include "Equipement.h"

#include <iomanip>
#include <iostream>
#include <stdexcept>

int Equipement::prochainId = 1;
int Equipement::nbEquipementsActifs = 0;
bool Equipement::traceDestruction = false;

std::string etatToString(EtatEquipement etat) {
    switch (etat) {
        case EtatEquipement::EN_SERVICE:
            return "En service";
        case EtatEquipement::EN_MAINTENANCE:
            return "En maintenance";
        case EtatEquipement::HORS_SERVICE:
            return "Hors service";
    }
    return "Inconnu";
}

void Equipement::validerChaineNonVide(const std::string& valeur, const std::string& nomChamp) {
    if (valeur.empty() || valeur.find_first_not_of(" \t\n\r") == std::string::npos) {
        throw std::invalid_argument("Le champ '" + nomChamp + "' ne peut pas etre vide.");
    }
}

void Equipement::validerAnnee(int annee) {
    if (annee < 1990) {
        throw std::invalid_argument("L'annee d'acquisition doit etre superieure ou egale a 1990.");
    }
}

void Equipement::validerPrix(double prix) {
    if (prix <= 0.0) {
        throw std::invalid_argument("Le prix d'achat doit etre strictement positif.");
    }
}

int Equipement::validerEtAllouerId(const std::string& numeroSerie,
                                     const std::string& marque,
                                     const std::string& modele,
                                     int anneeAcquisition,
                                     double prixAchat) {
    validerChaineNonVide(numeroSerie, "numeroSerie");
    validerChaineNonVide(marque, "marque");
    validerChaineNonVide(modele, "modele");
    validerAnnee(anneeAcquisition);
    validerPrix(prixAchat);
    return prochainId++;
}

Equipement::Equipement(const std::string& numeroSerie,
                       const std::string& marque,
                       const std::string& modele,
                       int anneeAcquisition,
                       double prixAchat)
    : id(validerEtAllouerId(numeroSerie, marque, modele, anneeAcquisition, prixAchat)),
      numeroSerie(numeroSerie),
      marque(marque),
      modele(modele),
      anneeAcquisition(anneeAcquisition),
      prixAchat(prixAchat),
      etat(EtatEquipement::EN_SERVICE) {
    ++nbEquipementsActifs;
}

Equipement::Equipement(const Equipement& autre)
    : id(prochainId++),
      numeroSerie(autre.numeroSerie),
      marque(autre.marque),
      modele(autre.modele),
      anneeAcquisition(autre.anneeAcquisition),
      prixAchat(autre.prixAchat),
      etat(autre.etat) {
    ++nbEquipementsActifs;
}

Equipement& Equipement::operator=(const Equipement& autre) {
    if (this != &autre) {
        // L'identifiant unique de l'instance cible est preserve.
        numeroSerie = autre.numeroSerie;
        marque = autre.marque;
        modele = autre.modele;
        anneeAcquisition = autre.anneeAcquisition;
        prixAchat = autre.prixAchat;
        etat = autre.etat;
    }
    return *this;
}

Equipement::~Equipement() {
    --nbEquipementsActifs;
    if (traceDestruction) {
        std::cout << "  [TRACE] Destruction de l'equipement ID #" << id
                  << " (" << numeroSerie << ") -> actifs restants : "
                  << nbEquipementsActifs << "\n";
    }
}

int Equipement::getId() const {
    return id;
}

const std::string& Equipement::getNumeroSerie() const {
    return numeroSerie;
}

const std::string& Equipement::getMarque() const {
    return marque;
}

const std::string& Equipement::getModele() const {
    return modele;
}

int Equipement::getAnneeAcquisition() const {
    return anneeAcquisition;
}

double Equipement::getPrixAchat() const {
    return prixAchat;
}

EtatEquipement Equipement::getEtat() const {
    return etat;
}

void Equipement::setNumeroSerie(const std::string& nouveauNumeroSerie) {
    validerChaineNonVide(nouveauNumeroSerie, "numeroSerie");
    numeroSerie = nouveauNumeroSerie;
}

void Equipement::setMarque(const std::string& nouvelleMarque) {
    validerChaineNonVide(nouvelleMarque, "marque");
    marque = nouvelleMarque;
}

void Equipement::setModele(const std::string& nouveauModele) {
    validerChaineNonVide(nouveauModele, "modele");
    modele = nouveauModele;
}

void Equipement::setAnneeAcquisition(int nouvelleAnnee) {
    validerAnnee(nouvelleAnnee);
    anneeAcquisition = nouvelleAnnee;
}

void Equipement::setPrixAchat(double nouveauPrix) {
    validerPrix(nouveauPrix);
    prixAchat = nouveauPrix;
}

void Equipement::changerEtat(EtatEquipement nouvelEtat) {
    if (etat == EtatEquipement::HORS_SERVICE) {
        throw std::logic_error(
            "Transition refusee : l'equipement #" + std::to_string(id) +
            " est HORS_SERVICE (definitivement reforme).");
    }
    etat = nouvelEtat;
}

void Equipement::afficherInfos() const {
    const std::ios_base::fmtflags anciensFlags = std::cout.flags();
    const std::streamsize anciennePrecision = std::cout.precision();

    std::cout << "[ID #" << id << "] " << getCategorie()
              << " | SN: " << numeroSerie
              << " | " << marque << " " << modele
              << " (" << anneeAcquisition << ")\n"
              << "  Etat: " << etatToString(etat)
              << " | Prix achat: " << std::fixed << std::setprecision(2) << prixAchat << " EUR"
              << " | Maintenance/an: " << calculerCoutMaintenance() << " EUR\n";

    std::cout.flags(anciensFlags);
    std::cout.precision(anciennePrecision);
}

int Equipement::getNbEquipementsActifs() {
    return nbEquipementsActifs;
}

void Equipement::setTraceDestruction(bool activer) {
    traceDestruction = activer;
}
