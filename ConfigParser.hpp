// --------------------------- ConfigParser.hpp ---------------------------
//
// Diese Datei deklariert die Klasse GameConfigParser,
// die die Konfigurationsdatei für das Spiel einliest.
// Sie liest Konstanten und Decks beider Spieler.
//
// Gruppe: 051
//
// Autor: Miloš Đukarić, Florian Kerman, Stefan Jović
// ------------------------------------------------------------------------
#pragma once

#include <string>
#include <vector>

// -------------------------------------------------------------
// GameConfigParser: liest die Spielkonfiguration beim Start ein
// -------------------------------------------------------------
class GameConfigParser
{
public:
  // -------------------------------------------------------------
  //
  // Konstruktor. Versucht sofort, die angegebene Datei zu parsen.
  //
  // @param filePath Pfad zur Konfigurationsdatei
  // @throws std::runtime_error bei Lese- oder Formatfehlern
  //
  // -------------------------------------------------------------
  GameConfigParser(const std::string &filePath);

  // -------------------------------------------------------------
  //
  // Getter-Methoden für Konfigurationswerte aus der Datei.
  //
  // @return Ganzzahlen für jeden Parameter
  //
  // -------------------------------------------------------------
  int getPlayerHealth() const;

  int getMaxRounds() const;

  int getDeckSize() const;

  int getManaPoolStart() const;

  // -------------------------------------------------------------
  //
  // Gibt die geladenen Kartendecks für Spieler 1 und Spieler 2 zurück.
  //
  // @return Referenz auf Vektor mit Karten-IDs
  //
  // ------------------------------------------------------------
  const std::vector<std::string> &getPlayer1Deck() const;

  const std::vector<std::string> &getPlayer2Deck() const;

private:
  int playerHealth;
  int maxRounds;
  int deckSize;
  int manaPoolStart;
  std::vector<std::string> deck1;
  std::vector<std::string> deck2;

  // -------------------------------------------------------------
  //
  // Liest die Konfigurationsdatei und speichert alle Werte.
  //
  // @param filePath Pfad zur Datei
  // @throws std::runtime_error bei Formatfehler
  //
  // -------------------------------------------------------------
  void parseFile(const std::string &filePath);

  // -------------------------------------------------------------
  //
  // Hilfsfunktion: Trennt eine Zeile mit Karten-IDs anhand von Semikolon.
  //
  // @param line Zeile mit IDs (z. B. "ID1;ID2;ID3")
  // @return Vektor mit einzelnen IDs
  //
  // -------------------------------------------------------------
  std::vector<std::string> splitIds(const std::string &line) const;
};
