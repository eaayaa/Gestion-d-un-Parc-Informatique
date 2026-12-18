#ifndef POSTE_TRAVAIL_H
#define POSTE_TRAVAIL_H

#include "Equipement.h"
#include <string>

/**
 * @brief Represente un poste de travail (fixe ou portable) affecte a un collaborateur.
 */
class PosteTravail : public Equipement {
private:
    std::string os;
    int ramGo;
    std::string utilisateur;

    static void validerParametres(const std::string& os,
                                  int ramGo,
                                  const std::string& utilisateur);

public:
    PosteTravail(const std::string& numeroSerie,
                 const std::string& marque,
                 const std::string& modele,
                 int anneeAcquisition,
                 double prixAchat,
                 const std::string& os,
                 int ramGo,
                 const std::string& utilisateur = "Non affecte");

    const std::string& getOs() const;
    int getRamGo() const;
    const std::string& getUtilisateur() const;

    void affecterUtilisateur(const std::string& nom);

    std::string getCategorie() const override;
    double calculerCoutMaintenance() const override;
    void afficherInfos() const override;
};

#endif // POSTE_TRAVAIL_H
