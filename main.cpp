#include "Equipement.h"
#include "EquipementReseau.h"
#include "ParcInformatique.h"
#include "PosteTravail.h"
#include "Serveur.h"

#include <cassert>
#include <cmath>
#include <iomanip>
#include <iostream>
#include <limits>
#include <memory>
#include <stdexcept>
#include <string>

namespace {

bool presqueEgal(double a, double b, double eps = 1e-6) {
    return std::fabs(a - b) <= eps;
}

void afficherSeparateur(const std::string& titre) {
    std::cout << "\n================================================================================\n"
              << "  " << titre << "\n"
              << "================================================================================\n";
}

void afficherRecapitulatif(const ParcInformatique& parc) {
    const std::ios_base::fmtflags anciensFlags = std::cout.flags();
    const std::streamsize anciennePrecision = std::cout.precision();

    std::cout << "================================================================================\n"
              << "  Nombre d'equipements dans le parc        : " << parc.getNombreEquipements() << "\n"
              << "  Nombre total d'equipements actifs memoire : " << Equipement::getNbEquipementsActifs() << "\n"
              << "  Cout total d'acquisition du parc          : "
              << std::fixed << std::setprecision(2) << parc.calculerCoutTotalAcquisition() << " EUR\n"
              << "  Cout annuel global de maintenance         : "
              << parc.calculerCoutTotalMaintenance() << " EUR\n"
              << "================================================================================\n";

    std::cout.flags(anciensFlags);
    std::cout.precision(anciennePrecision);
}

void executerTestsUnitairesParties2a4() {
    afficherSeparateur("VALIDATION PARTIES 2, 3 ET 4 : ENCAPSULATION, CYCLE DE VIE ET HERITAGE");

    // 1. Verification du compteur avant le bloc
    std::cout << "[Test 3.1] Equipements actifs avant le bloc : "
              << Equipement::getNbEquipementsActifs() << "\n";
    assert(Equipement::getNbEquipementsActifs() == 0);

    // 2. Verification du cycle de vie dans un bloc { ... } (pile + unique_ptr + copie)
    Equipement::setTraceDestruction(true);
    {
        PosteTravail postePile("SN-TEST-01", "Dell", "Latitude 5540", 2024, 1400.0,
                               "Ubuntu 24.04 LTS", 64, "A. Hassoune");
        PosteTravail copiePoste(postePile); // Constructeur de copie : nouvel id unique
        auto srvHeap = std::make_unique<Serveur>("SN-TEST-02", "HPE", "ProLiant DL380", 2023,
                                                 6500.0, 32, 8.0, true);
        auto netHeap = std::make_unique<EquipementReseau>("SN-TEST-03", "Cisco", "Catalyst 9200",
                                                          2022, 2200.0, 48, 10.0, "192.168.10.1");
        Serveur srv8Coeurs("SN-TEST-04", "Dell", "PowerEdge R250", 2024, 3000.0, 8, 2.0, false);
        PosteTravail poste16Go("SN-TEST-05", "Lenovo", "ThinkPad T14", 2024, 1000.0, "Windows 11", 16);
        EquipementReseau net1Gbps("SN-TEST-06", "TP-Link", "TL-SG1024", 2024, 500.0, 24, 1.0, "192.168.1.2");

        std::cout << "[Test 3.2] ID original = #" << postePile.getId()
                  << " vs ID copie = #" << copiePoste.getId() << "\n";
        assert(postePile.getId() != copiePoste.getId());

        std::cout << "[Test 3.3] Equipements actifs a l'interieur du bloc : "
                  << Equipement::getNbEquipementsActifs() << "\n";
        assert(Equipement::getNbEquipementsActifs() == 7);

        // Verification des formules de maintenance (Section 5.4)
        // Poste (RAM=64 > 32) : 5% de 1400 + 25 = 70 + 25 = 95.00
        assert(presqueEgal(postePile.calculerCoutMaintenance(), 95.0));
        // Serveur (CPU=32 > 16) : 10% de 6500 + (32-16)*15 = 650 + 240 = 890.00
        assert(presqueEgal(srvHeap->calculerCoutMaintenance(), 890.0));
        // Serveur 8 coeurs (<= 16) : 10% de 3000 = 300.00
        assert(presqueEgal(srv8Coeurs.calculerCoutMaintenance(), 300.0));
        // Reseau (Debit=10 >= 10, 48 ports) : 7% de 2200 + 48*5 = 154 + 240 = 394.00
        assert(presqueEgal(netHeap->calculerCoutMaintenance(), 394.0));
        // Cas sans majoration (Poste <= 32 Go et Reseau < 10 Gbps)
        assert(presqueEgal(poste16Go.calculerCoutMaintenance(), 50.0));
        assert(presqueEgal(net1Gbps.calculerCoutMaintenance(), 35.0));

        const std::ios_base::fmtflags f = std::cout.flags();
        const std::streamsize p = std::cout.precision();
        std::cout << std::fixed << std::setprecision(2)
                  << "[Test 4.1] Poste(64Go)=" << postePile.calculerCoutMaintenance()
                  << " EUR | Poste(16Go)=" << poste16Go.calculerCoutMaintenance()
                  << " EUR | Serveur(32c)=" << srvHeap->calculerCoutMaintenance()
                  << " EUR | Serveur(8c)=" << srv8Coeurs.calculerCoutMaintenance()
                  << " EUR | Reseau(10G)=" << netHeap->calculerCoutMaintenance()
                  << " EUR | Reseau(1G)=" << net1Gbps.calculerCoutMaintenance() << " EUR\n";

        // Test des transitions d'etats (Partie 2)
        std::cout << "[Test 2.1] Etat initial : " << etatToString(postePile.getEtat()) << "\n";
        postePile.changerEtat(EtatEquipement::EN_MAINTENANCE);
        std::cout << "           Apres mise en maintenance : " << etatToString(postePile.getEtat()) << "\n";
        postePile.changerEtat(EtatEquipement::HORS_SERVICE);
        std::cout << "           Apres reforme : " << etatToString(postePile.getEtat())
                  << " (maintenance = " << postePile.calculerCoutMaintenance() << " EUR)\n";
        std::cout.flags(f);
        std::cout.precision(p);
        assert(presqueEgal(postePile.calculerCoutMaintenance(), 0.0));

        bool exceptionEtatLevee = false;
        try {
            postePile.changerEtat(EtatEquipement::EN_SERVICE);
        } catch (const std::logic_error& e) {
            exceptionEtatLevee = true;
            std::cout << "[Test 2.2] Regle metier verifiee (exception attendue) : " << e.what() << "\n";
        }
        assert(exceptionEtatLevee);
    }
    Equipement::setTraceDestruction(false);

    std::cout << "[Test 3.4] Equipements actifs apres sortie du bloc : "
              << Equipement::getNbEquipementsActifs() << "\n";
    assert(Equipement::getNbEquipementsActifs() == 0);

    // 3. Cas limites de validation des constructeurs / mutateurs
    int exceptionsValidation = 0;
    try {
        PosteTravail invalide("", "HP", "EliteBook", 2024, 1200.0, "Windows 11", 16);
    } catch (const std::invalid_argument& e) {
        ++exceptionsValidation;
        std::cout << "[Test Limite 1] Numero de serie vide rejete : " << e.what() << "\n";
    }
    try {
        Serveur invalide("SN-ERR-1", "Dell", "R750", 2024, -500.0, 16, 4.0, true);
    } catch (const std::invalid_argument& e) {
        ++exceptionsValidation;
        std::cout << "[Test Limite 2] Prix negatif rejete : " << e.what() << "\n";
    }
    try {
        EquipementReseau invalide("SN-ERR-2", "Cisco", "ISR", 1985, 900.0, 8, 1.0, "10.0.0.1");
    } catch (const std::invalid_argument& e) {
        ++exceptionsValidation;
        std::cout << "[Test Limite 3] Annee < 1990 rejetee : " << e.what() << "\n";
    }
    try {
        PosteTravail invalide("SN-ERR-3", "Lenovo", "ThinkPad", 2024, 1100.0, "Linux", 0);
    } catch (const std::invalid_argument& e) {
        ++exceptionsValidation;
        std::cout << "[Test Limite 4] RAM <= 0 rejetee : " << e.what() << "\n";
    }
    assert(exceptionsValidation == 4);
    assert(Equipement::getNbEquipementsActifs() == 0);
}

void executerScenarioCompletPartie6() {
    afficherSeparateur("SCENARIO COMPLET DU GESTIONNAIRE DE PARC (PARTIES 5 & 6)");

    {
        ParcInformatique parc;

        // 1. Enregistrement de 6 equipements varies (2 postes, 2 serveurs, 2 reseau)
        auto p1 = std::make_unique<PosteTravail>(
            "DELL-2024-001", "Dell", "Latitude 5540", 2024, 1400.0,
            "Ubuntu 24.04 LTS", 64, "M. Ben Abdellah");
        const int idPoste1 = p1->getId();

        auto p2 = std::make_unique<PosteTravail>(
            "HP-2025-014", "HP", "EliteBook 840 G10", 2025, 1150.0,
            "Windows 11 Pro", 16); // Utilisateur par defaut : "Non affecte"
        const int idPoste2 = p2->getId();

        auto s1 = std::make_unique<Serveur>(
            "HPE-SRV-104", "HPE", "ProLiant DL380", 2023, 6500.0,
            32, 8.0, true);
        const int idServeur1 = s1->getId();

        auto s2 = std::make_unique<Serveur>(
            "DELL-SRV-208", "Dell", "PowerEdge R550", 2024, 4200.0,
            16, 4.0, false);

        auto r1 = std::make_unique<EquipementReseau>(
            "CSCO-SW-09", "Cisco", "Catalyst 9200", 2022, 2200.0,
            48, 10.0, "192.168.10.1");
        const int idReseau1 = r1->getId();

        auto r2 = std::make_unique<EquipementReseau>(
            "ARUB-AP-21", "Aruba", "AP-515", 2024, 650.0,
            2, 2.5, "192.168.10.50");

        assert(parc.ajouterEquipement(std::move(p1)));
        assert(parc.ajouterEquipement(std::move(p2)));
        assert(parc.ajouterEquipement(std::move(s1)));
        assert(parc.ajouterEquipement(std::move(s2)));
        assert(parc.ajouterEquipement(std::move(r1)));
        assert(parc.ajouterEquipement(std::move(r2)));
        std::cout << "[Etape 1] 6 equipements enregistres avec succes.\n";

        // 2. Test du rejet d'un ajout comportant un numero de serie deja existant
        auto doublon = std::make_unique<PosteTravail>(
            "DELL-2024-001", "Dell", "OptiPlex 7010", 2025, 950.0,
            "Windows 11 Pro", 16);
        const bool ajoutDoublon = parc.ajouterEquipement(std::move(doublon));
        std::cout << "[Etape 2] Tentative d'ajout du doublon SN 'DELL-2024-001' -> "
                  << (ajoutDoublon ? "ACCEPTEE (anomalie)" : "REJETEE (conforme)") << "\n";
        assert(!ajoutDoublon);

        // 3. Affectation d'un utilisateur a un poste de travail apres recherche par id
        Equipement* trouve = parc.rechercherParId(idPoste2);
        assert(trouve != nullptr);
        if (auto* poste = dynamic_cast<PosteTravail*>(trouve)) {
            poste->affecterUtilisateur("Mme. Aya Hassoune");
            std::cout << "[Etape 3] Poste ID #" << idPoste2
                      << " affecte a : " << poste->getUtilisateur() << "\n";
        }
        assert(parc.rechercherParNumeroSerie("ARUB-AP-21") != nullptr);
        assert(parc.rechercherParId(99999) == nullptr);

        // 4. Passage d'un serveur en EN_MAINTENANCE et d'un equipement reseau en HORS_SERVICE
        Equipement* srv = parc.rechercherParId(idServeur1);
        assert(srv != nullptr);
        srv->changerEtat(EtatEquipement::EN_MAINTENANCE);
        std::cout << "[Etape 4a] Serveur ID #" << idServeur1
                  << " passe en etat : " << etatToString(srv->getEtat()) << "\n";

        Equipement* sw = parc.rechercherParId(idReseau1);
        assert(sw != nullptr);
        sw->changerEtat(EtatEquipement::HORS_SERVICE);
        std::cout << "[Etape 4b] Equipement reseau ID #" << idReseau1
                  << " passe en etat : " << etatToString(sw->getEtat())
                  << " -> Cout maintenance = " << std::fixed << std::setprecision(2)
                  << sw->calculerCoutMaintenance() << " EUR\n";
        assert(presqueEgal(sw->calculerCoutMaintenance(), 0.0));

        // Verification qu'on ne peut plus reactiver l'equipement HORS_SERVICE
        bool refusReactivation = false;
        try {
            sw->changerEtat(EtatEquipement::EN_SERVICE);
        } catch (const std::logic_error& e) {
            refusReactivation = true;
            std::cout << "[Etape 4c] Tentative de reactivation refusee : " << e.what() << "\n";
        }
        assert(refusReactivation);

        // 5. Affichage de l'inventaire complet puis filtre EN_SERVICE
        std::cout << "\n=== INVENTAIRE COMPLET DU PARC INFORMATIQUE ===\n";
        parc.afficherInventaire();

        std::cout << "\n=== INVENTAIRE FILTRE : EQUIPEMENTS EN SERVICE ===\n";
        parc.afficherParEtat(EtatEquipement::EN_SERVICE);

        // 6. Recapitulatif financier initial
        std::cout << "\n=== RECAPITULATIF FINANCIER INITIAL ===\n";
        afficherRecapitulatif(parc);

        // 7. Suppression d'un equipement par son identifiant et verification des statistiques
        std::cout << "\n[Etape 7] Suppression de l'equipement ID #" << idPoste1 << "...\n";
        const bool supprime = parc.supprimerEquipement(idPoste1);
        assert(supprime);
        assert(parc.rechercherParId(idPoste1) == nullptr);
        assert(!parc.supprimerEquipement(idPoste1)); // Seconde suppression doit retourner false

        std::cout << "\n=== RECAPITULATIF FINANCIER APRES SUPPRESSION ===\n";
        afficherRecapitulatif(parc);
        assert(parc.getNombreEquipements() == 5);
        assert(Equipement::getNbEquipementsActifs() == 5);
    }

    std::cout << "\n[Verification finale] Equipements actifs apres destruction du parc : "
              << Equipement::getNbEquipementsActifs() << " (aucune fuite memoire)\n";
    assert(Equipement::getNbEquipementsActifs() == 0);
}

void viderEntree() {
    std::cin.clear();
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

void executerMenuInteractif() {
    ParcInformatique parc;
    int choix = -1;

    while (choix != 0) {
        std::cout << "\n=== MENU GESTION DE PARC INFORMATIQUE ===\n"
                  << "1. Ajouter un Poste de travail\n"
                  << "2. Ajouter un Serveur\n"
                  << "3. Ajouter un Equipement reseau\n"
                  << "4. Rechercher par ID\n"
                  << "5. Rechercher par numero de serie\n"
                  << "6. Affecter un utilisateur a un poste de travail\n"
                  << "7. Changer l'etat d'un equipement\n"
                  << "8. Supprimer un equipement par ID\n"
                  << "9. Afficher l'inventaire complet\n"
                  << "10. Afficher l'inventaire par etat\n"
                  << "11. Afficher le recapitulatif financier\n"
                  << "0. Quitter\n"
                  << "Votre choix : ";

        if (!(std::cin >> choix)) {
            if (std::cin.eof()) {
                break;
            }
            viderEntree();
            std::cout << "Entree invalide.\n";
            continue;
        }
        viderEntree();

        try {
            if (choix == 1) {
                std::string sn, marque, modele, os, user;
                int annee = 0, ram = 0;
                double prix = 0.0;
                std::cout << "Numero de serie : "; std::getline(std::cin, sn);
                std::cout << "Marque : "; std::getline(std::cin, marque);
                std::cout << "Modele : "; std::getline(std::cin, modele);
                std::cout << "Annee acquisition (>= 1990) : "; std::cin >> annee;
                std::cout << "Prix d'achat (> 0) : "; std::cin >> prix; viderEntree();
                std::cout << "OS : "; std::getline(std::cin, os);
                std::cout << "RAM (Go) : "; std::cin >> ram; viderEntree();
                std::cout << "Utilisateur (laisser vide pour 'Non affecte') : ";
                std::getline(std::cin, user);
                auto ptr = user.empty()
                    ? std::make_unique<PosteTravail>(sn, marque, modele, annee, prix, os, ram)
                    : std::make_unique<PosteTravail>(sn, marque, modele, annee, prix, os, ram, user);
                const int id = ptr->getId();
                if (parc.ajouterEquipement(std::move(ptr))) {
                    std::cout << "Poste de travail ajoute avec ID #" << id << ".\n";
                } else {
                    std::cout << "Echec : numero de serie deja existant.\n";
                }
            } else if (choix == 2) {
                std::string sn, marque, modele;
                int annee = 0, coeurs = 0, virt = 0;
                double prix = 0.0, stockage = 0.0;
                std::cout << "Numero de serie : "; std::getline(std::cin, sn);
                std::cout << "Marque : "; std::getline(std::cin, marque);
                std::cout << "Modele : "; std::getline(std::cin, modele);
                std::cout << "Annee acquisition (>= 1990) : "; std::cin >> annee;
                std::cout << "Prix d'achat (> 0) : "; std::cin >> prix;
                std::cout << "Nombre de coeurs CPU : "; std::cin >> coeurs;
                std::cout << "Stockage (To) : "; std::cin >> stockage;
                std::cout << "Virtualise (1=Oui, 0=Non) : "; std::cin >> virt;
                viderEntree();
                auto ptr = std::make_unique<Serveur>(sn, marque, modele, annee, prix,
                                                     coeurs, stockage, virt != 0);
                const int id = ptr->getId();
                if (parc.ajouterEquipement(std::move(ptr))) {
                    std::cout << "Serveur ajoute avec ID #" << id << ".\n";
                } else {
                    std::cout << "Echec : numero de serie deja existant.\n";
                }
            } else if (choix == 3) {
                std::string sn, marque, modele, ip;
                int annee = 0, ports = 0;
                double prix = 0.0, debit = 0.0;
                std::cout << "Numero de serie : "; std::getline(std::cin, sn);
                std::cout << "Marque : "; std::getline(std::cin, marque);
                std::cout << "Modele : "; std::getline(std::cin, modele);
                std::cout << "Annee acquisition (>= 1990) : "; std::cin >> annee;
                std::cout << "Prix d'achat (> 0) : "; std::cin >> prix;
                std::cout << "Nombre de ports : "; std::cin >> ports;
                std::cout << "Debit max (Gbps) : "; std::cin >> debit; viderEntree();
                std::cout << "Adresse IP admin : "; std::getline(std::cin, ip);
                auto ptr = std::make_unique<EquipementReseau>(sn, marque, modele, annee, prix,
                                                              ports, debit, ip);
                const int id = ptr->getId();
                if (parc.ajouterEquipement(std::move(ptr))) {
                    std::cout << "Equipement reseau ajoute avec ID #" << id << ".\n";
                } else {
                    std::cout << "Echec : numero de serie deja existant.\n";
                }
            } else if (choix == 4) {
                int id = 0;
                std::cout << "ID a rechercher : "; std::cin >> id; viderEntree();
                Equipement* eq = parc.rechercherParId(id);
                if (eq != nullptr) {
                    eq->afficherInfos();
                } else {
                    std::cout << "Equipement introuvable.\n";
                }
            } else if (choix == 5) {
                std::string sn;
                std::cout << "Numero de serie : "; std::getline(std::cin, sn);
                Equipement* eq = parc.rechercherParNumeroSerie(sn);
                if (eq != nullptr) {
                    eq->afficherInfos();
                } else {
                    std::cout << "Equipement introuvable.\n";
                }
            } else if (choix == 6) {
                int id = 0;
                std::string nom;
                std::cout << "ID du poste de travail : "; std::cin >> id; viderEntree();
                Equipement* eq = parc.rechercherParId(id);
                auto* poste = dynamic_cast<PosteTravail*>(eq);
                if (poste != nullptr) {
                    std::cout << "Nom de l'utilisateur : "; std::getline(std::cin, nom);
                    poste->affecterUtilisateur(nom);
                    std::cout << "Utilisateur affecte.\n";
                } else {
                    std::cout << "Aucun poste de travail trouve pour cet ID.\n";
                }
            } else if (choix == 7) {
                int id = 0, codeEtat = 0;
                std::cout << "ID de l'equipement : "; std::cin >> id;
                Equipement* eq = parc.rechercherParId(id);
                if (eq == nullptr) {
                    viderEntree();
                    std::cout << "Equipement introuvable.\n";
                } else {
                    std::cout << "Nouvel etat (0=En service, 1=En maintenance, 2=Hors service) : ";
                    std::cin >> codeEtat; viderEntree();
                    if (codeEtat == 0) eq->changerEtat(EtatEquipement::EN_SERVICE);
                    else if (codeEtat == 1) eq->changerEtat(EtatEquipement::EN_MAINTENANCE);
                    else if (codeEtat == 2) eq->changerEtat(EtatEquipement::HORS_SERVICE);
                    else std::cout << "Code etat invalide.\n";
                }
            } else if (choix == 8) {
                int id = 0;
                std::cout << "ID a supprimer : "; std::cin >> id; viderEntree();
                std::cout << (parc.supprimerEquipement(id)
                                  ? "Equipement supprime.\n"
                                  : "Equipement introuvable.\n");
            } else if (choix == 9) {
                parc.afficherInventaire();
            } else if (choix == 10) {
                int codeEtat = 0;
                std::cout << "Etat (0=En service, 1=En maintenance, 2=Hors service) : ";
                std::cin >> codeEtat; viderEntree();
                if (codeEtat == 0) parc.afficherParEtat(EtatEquipement::EN_SERVICE);
                else if (codeEtat == 1) parc.afficherParEtat(EtatEquipement::EN_MAINTENANCE);
                else if (codeEtat == 2) parc.afficherParEtat(EtatEquipement::HORS_SERVICE);
                else std::cout << "Code etat invalide.\n";
            } else if (choix == 11) {
                afficherRecapitulatif(parc);
            }
        } catch (const std::exception& e) {
            std::cout << "Erreur : " << e.what() << "\n";
        }
    }
}

} // namespace

int main(int argc, char* argv[]) {
    if (argc > 1 && std::string(argv[1]) == "--menu") {
        executerMenuInteractif();
        return 0;
    }

    executerTestsUnitairesParties2a4();
    executerScenarioCompletPartie6();

    std::cout << "\n[OK] Tous les scenarios de test se sont executes avec succes.\n"
              << "[Astuce] Lancez './gestion_parc --menu' pour acceder au menu interactif.\n";
    return 0;
}
