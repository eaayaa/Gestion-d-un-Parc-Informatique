#ifndef SERVEUR_H
#define SERVEUR_H

#include "Equipement.h"
#include <string>

/**
 * @brief Represente un serveur d'hebergement d'applications, de donnees ou de calcul.
 */
class Serveur : public Equipement {
private:
    int nbCoeurs;
    double stockageTo;
    bool estVirtualise;

    static void validerParametres(int nbCoeurs, double stockageTo);

public:
    Serveur(const std::string& numeroSerie,
            const std::string& marque,
            const std::string& modele,
            int anneeAcquisition,
            double prixAchat,
            int nbCoeurs,
            double stockageTo,
            bool estVirtualise);

    int getNbCoeurs() const;
    double getStockageTo() const;
    bool getEstVirtualise() const;

    std::string getCategorie() const override;
    double calculerCoutMaintenance() const override;
    void afficherInfos() const override;
};

#endif // SERVEUR_H
