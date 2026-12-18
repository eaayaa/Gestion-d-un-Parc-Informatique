#ifndef PARC_INFORMATIQUE_H
#define PARC_INFORMATIQUE_H

#include "Equipement.h"
#include <cstddef>
#include <memory>
#include <string>
#include <vector>

/**
 * @brief Gestionnaire centralise d'une collection heterogene d'equipements.
 *
 * Possede ses equipements par composition via std::unique_ptr<Equipement>,
 * garantissant une liberation memoire automatique et l'interdiction de copie
 * accidentelle.
 */
class ParcInformatique {
private:
    std::vector<std::unique_ptr<Equipement>> equipements;

public:
    ParcInformatique() = default;
    ~ParcInformatique() = default;

    ParcInformatique(const ParcInformatique&) = delete;
    ParcInformatique& operator=(const ParcInformatique&) = delete;

    ParcInformatique(ParcInformatique&&) noexcept = default;
    ParcInformatique& operator=(ParcInformatique&&) noexcept = default;

    /**
     * @brief Ajoute un equipement au parc si son numero de serie est unique.
     * @param equipement Pointeur proprietaire vers l'equipement a integrer.
     * @return true si l'ajout a reussi, false si le pointeur est nul ou en cas de doublon.
     */
    bool ajouterEquipement(std::unique_ptr<Equipement> equipement);

    /**
     * @brief Recherche un equipement par son identifiant unique.
     * @return Pointeur brut non proprietaire, ou nullptr s'il est introuvable.
     */
    Equipement* rechercherParId(int id) const;

    /**
     * @brief Recherche un equipement par son numero de serie constructeur.
     * @return Pointeur brut non proprietaire, ou nullptr s'il est introuvable.
     */
    Equipement* rechercherParNumeroSerie(const std::string& sn) const;

    /**
     * @brief Supprime un equipement du parc et libere immediatement sa memoire.
     * @return true si l'equipement a ete trouve et supprime, false sinon.
     */
    bool supprimerEquipement(int id);

    void afficherInventaire() const;
    void afficherParEtat(EtatEquipement etat) const;

    double calculerCoutTotalAcquisition() const;
    double calculerCoutTotalMaintenance() const;
    std::size_t getNombreEquipements() const;
};

#endif // PARC_INFORMATIQUE_H
