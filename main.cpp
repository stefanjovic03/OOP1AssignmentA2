#include "Game.hpp"
#include <iostream>
#include <fstream>
#include <new>         // Für std::bad_alloc
#include <exception>   // Für std::exception

using namespace std;

/*
 * @brief Einstiegspunkt für die Kartenspiel-Anwendung.
 *
 * Diese main-Funktion verarbeitet die Kommandozeilenargumente, prüft die Konfigurationsdateien,
 * erstellt das Game-Objekt und führt den Game-Loop aus. Fehler werden dabei abgefangen und
 * sinnvolle Exit-Codes für verschiedene Fehlertypen zurückgegeben.
 *
 * @param argc Anzahl der Kommandozeilenargumente (es sollten 3 sein: Programmname + 2 Configs)
 * @param argv Array der Kommandozeilenargumente
 * @return int Exit-Code: 0 = Erfolg, 1 = Speicherfehler, 2 = falsche Nutzung,
 *                  3 = Konfigurationsdatei-Fehler, 5 = unbekannter schwerer Fehler
 */
int main(int argc, char **argv)
{
  try
  {
    // ---------------------------------------------------------------------
    // Überprüft die Anzahl der übergebenen Kommandozeilenargumente.
    // Erwartet genau 2 Argumente: die Game-Konfigurationsdatei und die Message-Konfigurationsdatei.
    // Falls nicht vorhanden, wird eine Fehlermeldung ausgegeben und mit Code 2 beendet.
    // ---------------------------------------------------------------------
    if (argc != 3)
    {
      cout << "[ERROR] Wrong number of parameters.\n";
      return 2;
    }

    // ---------------------------------------------------------------------
    // Liest die Pfade zu den Konfigurationsdateien aus den Argumenten.
    // gameCfg: Pfad zur Game-Konfiguration (Karten, Regeln, usw.)
    // msgCfg:  Pfad zur Message-Konfiguration (benutzerdefinierte Nachrichten)
    // ---------------------------------------------------------------------
    string gameCfg = argv[1];
    string msgCfg = argv[2];

    // ---------------------------------------------------------------------
    // Überprüft, ob die Game-Konfigurationsdatei existiert und geöffnet werden kann.
    // Falls nicht, wird eine Fehlermeldung ausgegeben und mit Code 3 beendet.
    // ---------------------------------------------------------------------
    ifstream gameFile(gameCfg);
    if (!gameFile.is_open())
    {
      cout << "[ERROR] Invalid file (" << gameCfg << ")." << endl;
      return 3;
    }

    // ---------------------------------------------------------------------
    // Überprüft, ob die Message-Konfigurationsdatei existiert und geöffnet werden kann.
    // Falls nicht, wird eine Fehlermeldung ausgegeben und mit Code 3 beendet.
    // ---------------------------------------------------------------------
    ifstream msgFile(msgCfg);
    if (!msgFile.is_open())
    {
      cerr << "[ERROR] Message config file '" << msgCfg << "' could not be opened." << endl;
      return 3;
    }

    // ---------------------------------------------------------------------
    // Initialisiert und startet den Game-Hauptloop.
    // Game-Objekt wird mit den gegebenen Konfigurationspfaden erstellt.
    // Der Rückgabewert von game.run() bestimmt den Exit-Code.
    // ---------------------------------------------------------------------
    Game game(gameCfg, msgCfg);
    return game.run();
  }
  // -------------------------------------------------------------------------
  // Spezielle Behandlung für Speicherfehler (bad_alloc).
  // -------------------------------------------------------------------------
  catch (const std::bad_alloc &e)
  {
    cerr << "[ERROR] Not enough memory: " << e.what() << endl;
    return 1;
  }
  // -------------------------------------------------------------------------
  // Behandelt andere Standard-Exceptions (z.B. Datei- oder Logikfehler).
  // -------------------------------------------------------------------------
  catch (const std::exception &e)
  {
    cerr << "[ERROR] Not enough memory: " << e.what() << endl;
    return 1;
  }
  // -------------------------------------------------------------------------
  // Catch-all für alle anderen unbekannten, kritischen Fehler.
  // -------------------------------------------------------------------------
  catch (...)
  {
    cerr << "[ERROR] Unknown fatal error occurred." << endl;
    return 5;
  }
}
