#ifndef EQUIPEMENT_RESEAU_H
#define EQUIPEMENT_RESEAU_H

#include "Equipement.h"
#include <string>

/**
 * @brief Represente un equipement d'interconnexion reseau (switch, routeur, borne).
 */
class EquipementReseau : public Equipement {
private:
    int nbPorts;
    double debitGbps;
    std::string adresseIP;

    static void validerParametres(int nbPorts,
                                  double debitGbps,
                                  const std::string& adresseIP);

public:
    EquipementReseau(const std::string& numeroSerie,
                     const std::string& marque,
                     const std::string& modele,
                     int anneeAcquisition,
                     double prixAchat,
                     int nbPorts,
                     double debitGbps,
                     const std::string& adresseIP);

    int getNbPorts() const;
    double getDebitGbps() const;
    const std::string& getAdresseIP() const;

    std::string getCategorie() const override;
    double calculerCoutMaintenance() const override;
    void afficherInfos() const override;
};

#endif // EQUIPEMENT_RESEAU_H
