#ifndef EQUIPEMENT_H
#define EQUIPEMENT_H

#include <string>

/**
 * @brief Etats possibles d'un equipement dans son cycle de vie.
 */
enum class EtatEquipement {
    EN_SERVICE,
    EN_MAINTENANCE,
    HORS_SERVICE
};

/**
 * @brief Convertit un EtatEquipement en chaine de caracteres lisible.
 * @param etat L'etat a convertir.
 * @return Representation textuelle ("En service", "En maintenance", "Hors service").
 */
std::string etatToString(EtatEquipement etat);

/**
 * @brief Classe abstraite de base representant un equipement informatique.
 *
 * Factorise les attributs communs, assure l'encapsulation des donnees,
 * gere l'auto-incrementation des identifiants uniques et le comptage
 * global des instances actives en memoire.
 */
class Equipement {
private:
    int id;
    std::string numeroSerie;
    std::string marque;
    std::string modele;
    int anneeAcquisition;
    double prixAchat;
    EtatEquipement etat;

    static int prochainId;
    static int nbEquipementsActifs;
    static bool traceDestruction;

    /**
     * @brief Valide les parametres de creation avant d'allouer un identifiant.
     * @throws std::invalid_argument si une precondition metier n'est pas respectee.
     */
    static int validerEtAllouerId(const std::string& numeroSerie,
                                  const std::string& marque,
                                  const std::string& modele,
                                  int anneeAcquisition,
                                  double prixAchat);

    static void validerChaineNonVide(const std::string& valeur, const std::string& nomChamp);
    static void validerAnnee(int annee);
    static void validerPrix(double prix);

public:
    /**
     * @brief Constructeur parametre principal.
     * Place l'equipement dans l'etat EN_SERVICE par defaut et lui attribue
     * un identifiant unique auto-incremente a partir de 1.
     */
    Equipement(const std::string& numeroSerie,
               const std::string& marque,
               const std::string& modele,
               int anneeAcquisition,
               double prixAchat);

    /**
     * @brief Constructeur de copie.
     * Attribue un nouvel identifiant unique a la copie afin qu'aucun couple
     * d'objets distincts en memoire ne partage le meme id.
     */
    Equipement(const Equipement& autre);

    /**
     * @brief Operateur d'affectation par copie.
     * Conserve l'identifiant unique de l'objet cible et copie les autres attributs.
     */
    Equipement& operator=(const Equipement& autre);

    /**
     * @brief Destructeur virtuel garantissant une liberation polymorphique sure.
     * Decremente le compteur global nbEquipementsActifs.
     */
    virtual ~Equipement();

    // --- Accesseurs (const) ---
    int getId() const;
    const std::string& getNumeroSerie() const;
    const std::string& getMarque() const;
    const std::string& getModele() const;
    int getAnneeAcquisition() const;
    double getPrixAchat() const;
    EtatEquipement getEtat() const;

    // --- Mutateurs controles ---
    void setNumeroSerie(const std::string& numeroSerie);
    void setMarque(const std::string& marque);
    void setModele(const std::string& modele);
    void setAnneeAcquisition(int anneeAcquisition);
    void setPrixAchat(double prixAchat);

    /**
     * @brief Modifie l'etat de l'equipement selon les regles de gestion.
     *
     * Politique de gestion d'erreur documentee : si l'equipement est deja dans
     * l'etat HORS_SERVICE, il est definitivement reforme ; toute tentative de
     * changement d'etat leve une exception std::logic_error.
     */
    void changerEtat(EtatEquipement nouvelEtat);

    // --- Methodes polymorphiques ---
    virtual double calculerCoutMaintenance() const = 0;
    virtual std::string getCategorie() const = 0;
    virtual void afficherInfos() const;

    // --- Membres statiques ---
    static int getNbEquipementsActifs();
    static void setTraceDestruction(bool activer);
};

#endif 