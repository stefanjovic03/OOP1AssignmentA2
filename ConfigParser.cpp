// --------------------------- ConfigParser.cpp ---------------------------
//
// Diese Datei implementiert die Klasse GameConfigParser.
// Sie lädt und analysiert die Konfigurationsdatei mit Werten wie
// Spielerleben, Rundengrenze, Deckgröße und Kartendecks zur Spielinitialisierung.
//
// Gruppe: Ø51
//
// Autor: Miloš Đukarić, Florian Kerman, Stefan Jović
// ------------------------------------------------------------------------
#include "ConfigParser.hpp"
#include <fstream>
#include <sstream>
#include <stdexcept>
#include <iostream>

using namespace std; // zur besseren Lesbarkeit Symbole aus std übernehmen
// ------------------------------------------------------------------------
//
// Konstruktor, der automatisch die angegebene Konfigurationsdatei lädt und verarbeitet.
//
// @param filePath Pfad zur Konfigurationsdatei
//
// ------------------------------------------------------------------------
GameConfigParser::GameConfigParser(const string &filePath)
{
  // Beim Erstellen wird die Konfigurationsdatei direkt eingelesen
  parseFile(filePath);
}

// ------------------------------------------------------------------------
//
// Getter-Methoden für die Spielparameter aus der Datei.
//
// @return Entsprechende int-Werte aus der Konfiguration
//
// ------------------------------------------------------------------------
int GameConfigParser::getPlayerHealth() const { return playerHealth; }
int GameConfigParser::getMaxRounds() const { return maxRounds; }
int GameConfigParser::getDeckSize() const { return deckSize; }
int GameConfigParser::getManaPoolStart() const { return manaPoolStart; }

// ------------------------------------------------------------------------
//
// Gibt die geladenen Kartendecks von Spieler 1 und 2 zurück.
//
// @return Referenz auf Vektor mit Karten-IDs
//
// ------------------------------------------------------------------------
const vector<string> &GameConfigParser::getPlayer1Deck() const { return deck1; }
const vector<string> &GameConfigParser::getPlayer2Deck() const { return deck2; }

// ------------------------------------------------------------------------
//
// Liest und überprüft Schritt für Schritt die Konfigurationsdatei.
// Prüft Header, liest Konstanten, überspringt Leerzeile, lädt beide Decks,
// und prüft, ob die Deckgröße stimmt.
//
// @param filePath Pfad zur Konfigurationsdatei
//
// @throws runtime_error bei Datei- oder Formatfehlern
//
// ------------------------------------------------------------------------
void GameConfigParser::parseFile(const string &filePath)
{
  ifstream in(filePath);
  if (!in.is_open())
  {
    throw runtime_error("Could not open game config file: " + filePath);
  }

  // 1) Liest und prüft den magischen Header („GAME“)
  string magic;
  getline(in, magic);
  if (magic != "GAME")
  {
    throw runtime_error("Invalid game config magic: " + magic);
  }

  // 2) Hilfsfunktion: Liest eine ganze Zahl pro Zeile
  auto readIntLine = [&](int &out)
  {
    string line;
    if (!getline(in, line)) throw runtime_error("Unexpected end of game config while reading integers");
    out = stoi(line);
  };

  // Liest die vier festen Konstanten aus der Datei
  readIntLine(playerHealth); // <PLAYER_HEALTH>
  readIntLine(maxRounds); // <MAX_ROUNDS>
  readIntLine(deckSize); // <DECK_SIZE>
  readIntLine(manaPoolStart); // <MANA_POOL_SIZE> – Startgröße des Mana-Pools
  manaPoolStart++;

  // 3) Überspringt die leere Trennzeile
  string blank;
  getline(in, blank);

  // 4) Liest die Deckzeilen beider Spieler (IDs durch Semikolon getrennt)
  string line1, line2;
  if (!getline(in, line1) || !getline(in, line2))
  {
    throw runtime_error("Missing deck lines in game config");
  }
  deck1 = splitIds(line1);
  deck2 = splitIds(line2);

  // 5) Prüft, ob jedes Deck die richtige Anzahl an Karten hat
  if ((int) deck1.size() != deckSize || (int) deck2.size() != deckSize)
  {
    throw runtime_error("Deck size mismatch in game config");
  }
}

// ------------------------------------------------------------------------
//
// Hilfsmethode zum Aufteilen einer Zeile mit Karten-IDs (durch ; getrennt).
//
// @param line Zeile aus der Konfigurationsdatei (z. B. "ID1;ID2;ID3")
// @return Vektor mit einzelnen Karten-IDs
//
// ------------------------------------------------------------------------
vector<string> GameConfigParser::splitIds(const string &line) const
{
  vector<string> ids;
  string token;
  stringstream ss(line);

  // Split on ';' and collect non-empty IDs
  while (getline(ss, token, ';'))
  {
    if (!token.empty()) ids.push_back(token);
  }
  return ids;
}
