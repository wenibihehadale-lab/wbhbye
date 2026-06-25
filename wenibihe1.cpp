using System;
using System.Collections.Generic;
using System.Linq;
using System.Runtime.InteropServices;

namespace Aerogest
{
    // --- Interopérabilité avec la bibliothèque C --------------------------------
    public static class StdLib
    {
        [DllImport("msvcrt.dll", CallingConvention = CallingConvention.Cdecl)]
        public static extern int printf(string format, __arglist);

        [DllImport("msvcrt.dll", CallingConvention = CallingConvention.Cdecl)]
        public static extern int scanf(string format, __arglist);

        [DllImport("msvcrt.dll", CallingConvention = CallingConvention.Cdecl)]
        public static extern int getchar();

        [DllImport("msvcrt.dll", CallingConvention = CallingConvention.Cdecl)]
        public static extern int fflush(IntPtr stream);

        public static readonly IntPtr stdout = (IntPtr)1;
        public static readonly IntPtr stdin = (IntPtr)0;
    }

    // --- Couleurs ANSI ------------------------------------------------------------
    public static class Color
    {
        public const string RESET   = "\u001b[0m";
        public const string BOLD    = "\u001b[1m";
        public const string DIM     = "\u001b[2m";
        public const string AMBER   = "\u001b[33m";
        public const string GREEN   = "\u001b[32m";
        public const string RED     = "\u001b[31m";
        public const string CYAN    = "\u001b[36m";
        public const string WHITE   = "\u001b[97m";
        public const string B_AMBER = "\u001b[1;33m";
        public const string B_GREEN = "\u001b[1;32m";
        public const string B_RED   = "\u001b[1;31m";
        public const string B_CYAN  = "\u001b[1;36m";
    }

    // --- Structures ---------------------------------------------------------------
    public struct Vol
    {
        public int Numero;
        public string Depart;
        public string Destination;
        public int PlacesDisponibles;
        public double Prix;
    }

    public struct Passager
    {
        public int Id;
        public string Nom;
        public int NumeroVol;
    }

    // --- Programme principal -----------------------------------------------------
    class Program
    {
        private static List<Vol> vols = new List<Vol>();
        private static List<Passager> passagers = new List<Passager>();

        // --- Utilitaires --------------------------------------------------------------

        // Lit une ligne entière proprement
        static string LireLigne(string invite)
        {
            StdLib.printf(invite, __arglist());
            
            string ligne = "";
            int c;
            while ((c = StdLib.getchar()) != '\n' && c != -1)
            {
                ligne += (char)c;
            }
            
            if (string.IsNullOrWhiteSpace(ligne)) return "";
            return ligne.Trim();
        }

        // Lit un entier avec validation
        static int LireEntier(string invite, int min = 0, int max = int.MaxValue)
        {
            int valeur;
            while (true)
            {
                StdLib.printf(invite, __arglist());
                if (StdLib.scanf("%d", __arglist(out valeur)) == 1 && valeur >= min && valeur <= max)
                {
                    // Vider le buffer
                    while (StdLib.getchar() != '\n') { }
                    return valeur;
                }
                // Vider le buffer
                while (StdLib.getchar() != '\n') { }
                StdLib.printf($"{Color.B_RED}  ? Entrée invalide. Entrez un nombre entre {min} et {max}.{Color.RESET}\n", __arglist());
            }
        }

        // Lit un double avec validation
        static double LireDouble(string invite, double min = 0.0)
        {
            double valeur;
            while (true)
            {
                StdLib.printf(invite, __arglist());
                if (StdLib.scanf("%lf", __arglist(out valeur)) == 1 && valeur >= min)
                {
                    // Vider le buffer
                    while (StdLib.getchar() != '\n') { }
                    return valeur;
                }
                // Vider le buffer
                while (StdLib.getchar() != '\n') { }
                StdLib.printf($"{Color.B_RED}  ? Entrée invalide. Entrez un nombre >= {min}.{Color.RESET}\n", __arglist());
            }
        }

        // Cherche un vol par numéro
        static Vol? TrouverVol(int numero)
        {
            return vols.FirstOrDefault(v => v.Numero == numero);
        }

        // Ligne de séparation stylée
        static void Separateur(char c = '-', int n = 52)
        {
            StdLib.printf(Color.DIM, __arglist());
            for (int i = 0; i < n; i++) StdLib.printf("%c", __arglist(c));
            StdLib.printf($"{Color.RESET}\n", __arglist());
        }

        // Formate un prix
        static string FormatPrix(double p)
        {
            return $"{p:F2} €";
        }

        // --- Affichage en-tête --------------------------------------------------------
        static void AfficherEntete()
        {
            StdLib.printf($"\n{Color.B_AMBER}", __arglist());
            Separateur('=');
            StdLib.printf("  ?  AEROGEST  ·  Gestion de compagnie aérienne\n", __arglist());
            Separateur('=');
            StdLib.printf(Color.RESET, __arglist());
        }

        // --- Menu principal -----------------------------------------------------------
        static void AfficherMenu()
        {
            StdLib.printf($"\n{Color.AMBER}", __arglist());
            Separateur();
            StdLib.printf(Color.RESET, __arglist());
            StdLib.printf($"{Color.BOLD}  Que voulez-vous faire ?{Color.RESET}\n", __arglist());
            StdLib.printf($"{Color.CYAN}  [1]{Color.RESET} Ajouter un vol\n", __arglist());
            StdLib.printf($"{Color.CYAN}  [2]{Color.RESET} Afficher tous les vols\n", __arglist());
            StdLib.printf($"{Color.CYAN}  [3]{Color.RESET} Rechercher un vol\n", __arglist());
            StdLib.printf($"{Color.CYAN}  [4]{Color.RESET} Réserver un billet\n", __arglist());
            StdLib.printf($"{Color.CYAN}  [5]{Color.RESET} Afficher les passagers\n", __arglist());
            StdLib.printf($"{Color.CYAN}  [6]{Color.RESET} Statistiques\n", __arglist());
            StdLib.printf($"{Color.RED}  [0]{Color.RESET} Quitter\n", __arglist());
            StdLib.printf($"{Color.AMBER}", __arglist());
            Separateur();
            StdLib.printf(Color.RESET, __arglist());
        }

        // --- Fonctions principales ----------------------------------------------------

        static void AjouterVol()
        {
            StdLib.printf($"\n{Color.B_CYAN}  +- Nouveau vol -+{Color.RESET}\n", __arglist());

            int numero = LireEntier("  Numéro de vol        : ", 1);
            if (TrouverVol(numero) != null)
            {
                StdLib.printf($"{Color.B_RED}  ? Le vol {numero} existe déjà.{Color.RESET}\n", __arglist());
                return;
            }

            string depart = LireLigne("  Ville de départ      : ");
            string destination = LireLigne("  Destination          : ");
            int places = LireEntier("  Places disponibles   : ", 1, 999);
            double prix = LireDouble("  Prix du billet (€)   : ", 0.01);

            vols.Add(new Vol { Numero = numero, Depart = depart, Destination = destination, 
                              PlacesDisponibles = places, Prix = prix });

            StdLib.printf($"{Color.B_GREEN}\n  ? Vol {numero} ({depart} ? {destination}) ajouté.{Color.RESET}\n", __arglist());
        }

        static void AfficherVols()
        {
            StdLib.printf($"\n{Color.B_CYAN}  +- Liste des vols -+{Color.RESET}\n", __arglist());

            if (vols.Count == 0)
            {
                StdLib.printf($"{Color.DIM}  Aucun vol enregistré.{Color.RESET}\n", __arglist());
                return;
            }

            // En-tête tableau
            StdLib.printf(Color.BOLD, __arglist());
            StdLib.printf("  %-6s%-18s%-18s%-8s%-12sStatut\n", __arglist("N° Vol", "Départ", "Destination", "Places", "Prix"));
            StdLib.printf(Color.RESET, __arglist());
            Separateur();

            foreach (var v in vols)
            {
                bool complet = (v.PlacesDisponibles == 0);
                string statut = complet
                    ? $"{Color.B_RED}COMPLET{Color.RESET}"
                    : $"{Color.B_GREEN}DISPO  {Color.RESET}";

                StdLib.printf($"  {Color.AMBER}%-6d{Color.RESET}%-18s%-18s%-8d%-12s%s\n", 
                    __arglist(v.Numero, v.Depart, v.Destination, v.PlacesDisponibles, FormatPrix(v.Prix), statut));
            }
            Separateur();
            StdLib.printf($"{Color.DIM}  {vols.Count} vol(s) au total.{Color.RESET}\n", __arglist());
        }

        static void RechercherVol()
        {
            int numero = LireEntier("\n  Numéro du vol à rechercher : ", 1);
            var v = TrouverVol(numero);

            if (v == null)
            {
                StdLib.printf($"{Color.B_RED}  ? Vol {numero} introuvable.{Color.RESET}\n", __arglist());
                return;
            }

            StdLib.printf($"\n{Color.B_CYAN}  +- Vol {v.Value.Numero} -+{Color.RESET}\n", __arglist());
            Separateur();
            StdLib.printf($"  Départ      : {Color.WHITE}{v.Value.Depart}{Color.RESET}\n", __arglist());
            StdLib.printf($"  Destination : {Color.WHITE}{v.Value.Destination}{Color.RESET}\n", __arglist());
            StdLib.printf($"  Prix        : {Color.AMBER}{FormatPrix(v.Value.Prix)}{Color.RESET}\n", __arglist());

            if (v.Value.PlacesDisponibles > 0)
                StdLib.printf($"  Places      : {Color.B_GREEN}{v.Value.PlacesDisponibles} disponible(s){Color.RESET}\n", __arglist());
            else
                StdLib.printf($"  Places      : {Color.B_RED}COMPLET{Color.RESET}\n", __arglist());

            Separateur();
        }

        static void ReserverBillet()
        {
            if (vols.Count == 0)
            {
                StdLib.printf($"{Color.B_RED}\n  ? Aucun vol disponible.{Color.RESET}\n", __arglist());
                return;
            }

            // Afficher les vols disponibles
            StdLib.printf($"\n{Color.B_CYAN}  +- Réservation -+{Color.RESET}\n", __arglist());
            StdLib.printf($"{Color.DIM}  Vols avec places disponibles :{Color.RESET}\n", __arglist());
            bool auMoinsUn = false;
            foreach (var v in vols)
            {
                if (v.PlacesDisponibles > 0)
                {
                    StdLib.printf($"{Color.AMBER}    Vol {v.Numero}{Color.RESET} · {v.Depart} ? {v.Destination} · {v.PlacesDisponibles} place(s) · {FormatPrix(v.Prix)}\n", __arglist());
                    auMoinsUn = true;
                }
            }
            if (!auMoinsUn)
            {
                StdLib.printf($"{Color.B_RED}  ? Tous les vols sont complets.{Color.RESET}\n", __arglist());
                return;
            }

            int numero = LireEntier("\n  Numéro du vol choisi : ", 1);
            var vol = TrouverVol(numero);

            if (vol == null)
            {
                StdLib.printf($"{Color.B_RED}  ? Vol {numero} introuvable.{Color.RESET}\n", __arglist());
                return;
            }
            
            var v = vol.Value;
            if (v.PlacesDisponibles <= 0)
            {
                StdLib.printf($"{Color.B_RED}  ? Le vol {numero} est complet.{Color.RESET}\n", __arglist());
                return;
            }

            string nom = LireLigne("  Nom complet du passager : ");
            if (string.IsNullOrEmpty(nom))
            {
                StdLib.printf($"{Color.B_RED}  ? Le nom ne peut pas être vide.{Color.RESET}\n", __arglist());
                return;
            }

            int newId = passagers.Count + 1;
            passagers.Add(new Passager { Id = newId, Nom = nom, NumeroVol = numero });
            
            // Mettre à jour le vol
            int index = vols.FindIndex(x => x.Numero == numero);
            var volModif = vols[index];
            volModif.PlacesDisponibles--;
            vols[index] = volModif;

            StdLib.printf($"{Color.B_GREEN}\n  ? Billet réservé !{Color.RESET}\n", __arglist());
            Separateur();
            StdLib.printf($"  Passager    : {Color.WHITE}{nom}{Color.RESET}\n", __arglist());
            StdLib.printf($"  ID          : {Color.AMBER}#{newId:D3}{Color.RESET}\n", __arglist());
            StdLib.printf($"  Vol         : {Color.WHITE}{numero}{Color.RESET}\n", __arglist());
            StdLib.printf($"  Trajet      : {volModif.Depart} ? {volModif.Destination}\n", __arglist());
            StdLib.printf($"  Prix        : {Color.AMBER}{FormatPrix(volModif.Prix)}{Color.RESET}\n", __arglist());
            StdLib.printf($"  Places rest.: {volModif.PlacesDisponibles}\n", __arglist());
            Separateur();
        }

        static void AfficherPassagers()
        {
            StdLib.printf($"\n{Color.B_CYAN}  +- Liste des passagers -+{Color.RESET}\n", __arglist());

            if (passagers.Count == 0)
            {
                StdLib.printf($"{Color.DIM}  Aucun passager enregistré.{Color.RESET}\n", __arglist());
                return;
            }

            StdLib.printf(Color.BOLD, __arglist());
            StdLib.printf("  %-6s%-25s%-8sTrajet\n", __arglist("ID", "Nom", "N° Vol"));
            StdLib.printf(Color.RESET, __arglist());
            Separateur();

            foreach (var p in passagers)
            {
                var v = TrouverVol(p.NumeroVol);
                string trajet = v != null ? $"{v.Value.Depart} ? {v.Value.Destination}" : "—";

                StdLib.printf($"  {Color.AMBER}#{p.Id:D3}{Color.RESET}  %-25s%-8s%s\n", 
                    __arglist(p.Nom, p.NumeroVol.ToString(), trajet));
            }
            Separateur();
            StdLib.printf($"{Color.DIM}  {passagers.Count} passager(s) au total.{Color.RESET}\n", __arglist());
        }

        static void AfficherStatistiques()
        {
            StdLib.printf($"\n{Color.B_CYAN}  +- Statistiques -+{Color.RESET}\n", __arglist());
            Separateur();

            int totalPlaces = 0, volsComplets = 0;
            double revenu = 0.0;

            foreach (var v in vols)
            {
                totalPlaces += v.PlacesDisponibles;
                if (v.PlacesDisponibles == 0) volsComplets++;
            }
            foreach (var p in passagers)
            {
                var v = TrouverVol(p.NumeroVol);
                if (v != null) revenu += v.Value.Prix;
            }

            StdLib.printf($"  Vols enregistrés     : {Color.AMBER}{vols.Count}{Color.RESET}\n", __arglist());
            StdLib.printf($"  Vols complets        : {Color.B_RED}{volsComplets}{Color.RESET}\n", __arglist());
            StdLib.printf($"  Places encore dispos : {Color.B_GREEN}{totalPlaces}{Color.RESET}\n", __arglist());
            StdLib.printf($"  Passagers enregistrés: {Color.AMBER}{passagers.Count}{Color.RESET}\n", __arglist());
            StdLib.printf($"  Revenu total estimé  : {Color.B_AMBER}{FormatPrix(revenu)}{Color.RESET}\n", __arglist());

            // Vol le plus populaire
            if (passagers.Count > 0)
            {
                var compteur = new Dictionary<int, int>();
                foreach (var v in vols)
                {
                    int cnt = passagers.Count(p => p.NumeroVol == v.Numero);
                    compteur[v.Numero] = cnt;
                }
                
                if (compteur.Count > 0)
                {
                    var best = compteur.OrderByDescending(x => x.Value).First();
                    if (best.Value > 0)
                        StdLib.printf($"  Vol le plus demandé  : {Color.B_AMBER}Vol {best.Key} ({best.Value} réservation(s)){Color.RESET}\n", __arglist());
                }
            }
            Separateur();
        }

        // --- Main ---------------------------------------------------------------------
        static void Main(string[] args)
        {
            // Données de démonstration
            vols.Add(new Vol { Numero = 204, Depart = "Nouakchott", Destination = "Dakar", PlacesDisponibles = 4, Prix = 95.00 });
            vols.Add(new Vol { Numero = 318, Depart = "Casablanca", Destination = "Paris", PlacesDisponibles = 0, Prix = 310.50 });
            vols.Add(new Vol { Numero = 552, Depart = "Nouakchott", Destination = "Casablanca", PlacesDisponibles = 27, Prix = 140.00 });

            AfficherEntete();

            int choix = -1;
            do
            {
                AfficherMenu();
                choix = LireEntier("  Votre choix : ", 0, 6);

                switch (choix)
                {
                    case 1: AjouterVol(); break;
                    case 2: AfficherVols(); break;
                    case 3: RechercherVol(); break;
                    case 4: ReserverBillet(); break;
                    case 5: AfficherPassagers(); break;
                    case 6: AfficherStatistiques(); break;
                    case 0:
                        StdLib.printf($"{Color.B_AMBER}\n  Merci d'avoir utilisé AEROGEST. À bientôt !\n\n{Color.RESET}", __arglist());
                        break;
                }
            } while (choix != 0);
        }
    }
}
