// --------------------------- Game.hpp ---------------------------
//
// Deklariert die Game-Klasse, die den gesamten Ablauf des Kartenspiels verwaltet,
// einschließlich Setup, Runden, Spielern, Spielfeldzustand und Spielausgang.
//
// Gruppe: 051
//
// Autor: Miloš Đukarić, Florian Kerman, Stefan Jović
// ----------------------------------------------------------------
#pragma once

#include <string>
#include "ConfigParser.hpp"
#include "MessageConfigParser.hpp"
#include "CardFactory.hpp"
#include "Deck.hpp"
#include "Player.hpp"
#include "Board.hpp"

//---------------------------------------------------------------------------------------------------------------------
///
/// Enum-Klasse, die die Spielphase darstellt. Wird benutzt, um
/// zwischen Setup-Phase und Kampf-Phase zu unterscheiden.
///
/// @werte
/// Setup - Anfangsphase vor dem Kampf.
/// Battle - Hauptspielphase, in der Karten gespielt werden.
///
//---------------------------------------------------------------------------------------------------------------------
enum class Phase
{
  Setup,
  Battle
};

//---------------------------------------------------------------------------------------------------------------------
///
/// Enum-Klasse, die das Ergebnis des Spiels beschreibt.
///
/// @werte
/// None - Spiel läuft noch oder Ergebnis unklar.
/// P1_Wins - Spieler 1 hat gewonnen.
/// P2_Wins - Spieler 2 hat gewonnen.
/// Tie - Spiel endete unentschieden.
///
//---------------------------------------------------------------------------------------------------------------------
enum class GameResult
{
  None,
  P1_Wins,
  P2_Wins,
  Tie
};

//---------------------------------------------------------------------------------------------------------------------
///
/// Hauptklasse für das Spiel. Verwaltet Initialisierung, Spielerzustand,
/// Spielkonfiguration, Nachrichtenladen, Rundenablauf und Gewinnbedingungen.
///
/// Diese Klasse ist die zentrale Steuerung für die gesamte Spiel-Logik,
/// inklusive Setup und Ablauf für beide Spieler und das Spielfeld.
///
///---------------------------------------------------------------------------------------------------------------------
class Game
{
  public:
  //---------------------------------------------------------------------------------------------------------------------
  ///
  /// Konstruktor: initialisiert das Spiel mit Konfigurations- und Nachrichten-Dateien.
  ///
  /// @param gameConfigPath Pfad zur GAME-Konfigurationsdatei
  /// @param messageConfigPath Pfad zur MESSAGE-Konfigurationsdatei
  ///
  //---------------------------------------------------------------------------------------------------------------------
  Game(const std::string &gameConfigPath, const std::string &messageConfigPath);

  //---------------------------------------------------------------------------------------------------------------------
  ///
  /// Startet die Haupt-Spielschleife.
  ///
  /// @return 0 bei normalem Spielende
  ///
  //---------------------------------------------------------------------------------------------------------------------
  int run();

  int doneCounter = 0;

  //---------------------------------------------------------------------------------------------------------------------
  ///
  /// Gibt eine Referenz auf Spieler 1 zurück.
  ///
  /// @return Referenz auf Spieler 1
  ///
  //---------------------------------------------------------------------------------------------------------------------
  Player &getPlayer1() { return p1; }

  //---------------------------------------------------------------------------------------------------------------------
  ///
  /// Gibt eine Referenz auf Spieler 2 zurück.
  ///
  /// @return Referenz auf Spieler 2
  ///
  //---------------------------------------------------------------------------------------------------------------------
  Player &getPlayer2() { return p2; }

  //---------------------------------------------------------------------------------------------------------------------
  ///
  /// Gibt eine Referenz auf den aktuellen Spieler zurück.
  ///
  /// @return Referenz auf den aktuellen Spieler (Spieler 1 oder 2)
  ///
  //---------------------------------------------------------------------------------------------------------------------
  Player &getCurrentPlayer() { return (currentPlayerId == 1) ? p1 : p2; }

  //---------------------------------------------------------------------------------------------------------------------
  //
  /// Gibt eine Referenz auf den Gegner des aktuellen Spielers zurück.
  ///
  /// @return Referenz auf den Gegner des aktuellen Spielers
  ///
  //---------------------------------------------------------------------------------------------------------------------
  Player &getOpponentPlayer() { return (currentPlayerId == 1) ? p2 : p1; }

  //---------------------------------------------------------------------------------------------------------------------
  ///
  /// Wechselt den aktuellen Spieler von 1 zu 2 oder umgekehrt.
  ///
  //---------------------------------------------------------------------------------------------------------------------
  void switchPlayer() { currentPlayerId = (currentPlayerId == 1) ? 2 : 1; }

  //---------------------------------------------------------------------------------------------------------------------
  ///
  /// Gibt eine Referenz auf die Spielkonfiguration zurück.
  ///
  /// @return Referenz auf GameConfigParser
  ///
  //---------------------------------------------------------------------------------------------------------------------
  GameConfigParser &getConfig() { return cfg; }

  //---------------------------------------------------------------------------------------------------------------------
  ///
  /// Gibt eine konstante Referenz auf die Nachrichten-Konfiguration zurück.
  ///
  /// @return Konstante Referenz auf MessageConfigParser
  ///
  //---------------------------------------------------------------------------------------------------------------------
  const MessageConfigParser &getMessages() const { return msgs; }

  //---------------------------------------------------------------------------------------------------------------------
  ///
  /// Gibt die aktuelle Rundennummer zurück.
  ///
  /// @return Aktuelle Rundennummer als int
  ///
  //---------------------------------------------------------------------------------------------------------------------
  int getCurrentRound() const { return roundNumber; }

//---------------------------------------------------------------------------------------------------------------------
///
/// Gibt eine Referenz auf die Kartenfabrik zurück.
///
/// @return Referenz auf CardFactory
///
//---------------------------------------------------------------------------------------------------------------------
  CardFactory &getCardFactory() { return factory; }

//---------------------------------------------------------------------------------------------------------------------
///
/// Gibt eine Referenz auf das Spielfeld zurück.
///
/// @return Referenz auf Board
///
//---------------------------------------------------------------------------------------------------------------------
  Board &getBoard() { return board; }

//---------------------------------------------------------------------------------------------------------------------
///
/// Prüft, ob das Drucken des Spielfelds aktiviert ist.
///
/// @return true, wenn Drucken aktiviert ist, sonst false
///
//---------------------------------------------------------------------------------------------------------------------
  bool isBoardPrinting() const { return boardPrinting; }

//---------------------------------------------------------------------------------------------------------------------
///
/// Aktiviert oder deaktiviert das Drucken des Spielfelds.
///
/// @param on True zum Aktivieren, false zum Deaktivieren
///
//---------------------------------------------------------------------------------------------------------------------
  void setBoardPrinting(bool on) { boardPrinting = on; }

//---------------------------------------------------------------------------------------------------------------------
///
/// Gibt eine Referenz auf den angreifenden Spieler zurück.
///
/// @return Referenz auf den Angreifer
///
//---------------------------------------------------------------------------------------------------------------------
  Player &getAttacker() { return *attacker; }

//---------------------------------------------------------------------------------------------------------------------
///
/// Gibt eine Referenz auf den verteidigenden Spieler zurück.
///
/// @return Referenz auf den Verteidiger
///
//---------------------------------------------------------------------------------------------------------------------
  Player &getDefender() { return *defender; }

  //---------------------------------------------------------------------------------------------------------------------
  ///
  /// Konstante Version: Gibt den Angreifer zurück.
  ///
  /// @return Konstante Referenz auf den Angreifer
  ///
  //---------------------------------------------------------------------------------------------------------------------
  const Player &getAttacker() const;

  //---------------------------------------------------------------------------------------------------------------------
  ///
  /// Konstante Version: Gibt den Verteidiger zurück.
  ///
  /// @return Konstante Referenz auf den Verteidiger
  ///
  //---------------------------------------------------------------------------------------------------------------------
  const Player &getDefender() const;

  //---------------------------------------------------------------------------------------------------------------------
  ///
  /// Konstante Version: Gibt den aktuellen Spieler zurück.
  ///
  /// @return Konstante Referenz auf den aktuellen Spieler
  ///
  //---------------------------------------------------------------------------------------------------------------------
  const Player &getCurrentPlayer() const;

  //---------------------------------------------------------------------------------------------------------------------
  ///
  /// Setzt den Angreifer-Spieler.
  ///
  /// @param p Referenz auf den Spieler, der als Angreifer gesetzt wird
  ///
  //---------------------------------------------------------------------------------------------------------------------
  void setAttacker(Player &p) { attacker = &p; }

  //---------------------------------------------------------------------------------------------------------------------
  ///
  /// Setzt den Verteidiger-Spieler.
  ///
  /// @param p Referenz auf den Spieler, der als Verteidiger gesetzt wird
  ///
  //---------------------------------------------------------------------------------------------------------------------
  void setDefender(Player &p) { defender = &p; }

  //---------------------------------------------------------------------------------------------------------------------
  ///
  /// Gibt die aktuelle Rundenzahl zurück.
  ///
  /// @return Aktuelle Rundenzahl
  ///
  //---------------------------------------------------------------------------------------------------------------------
  int getRoundNumber() const { return roundNumber; }

  //---------------------------------------------------------------------------------------------------------------------
  ///
  /// Erhöht die Rundenzahl um 1.
  ///
  //---------------------------------------------------------------------------------------------------------------------
  void incrementRound();

  //---------------------------------------------------------------------------------------------------------------------
  ///
  /// Aktualisiert die Rollen von Angreifer und Verteidiger für eine neue Runde.
  ///
  //---------------------------------------------------------------------------------------------------------------------
  void updateRolesForNewRound();

  //---------------------------------------------------------------------------------------------------------------------
  ///
  /// Setzt den aktuellen Spieler anhand seiner ID.
  ///
  /// @param id Spieler-ID (1 oder 2)
  ///
  //---------------------------------------------------------------------------------------------------------------------
  void setCurrentPlayer(int id);

  //---------------------------------------------------------------------------------------------------------------------
  ///
  /// Prüft, ob der aktuelle Spieler der Verteidiger ist.
  ///
  /// @return true, wenn der aktuelle Spieler der Verteidiger ist, sonst false
  ///
  //---------------------------------------------------------------------------------------------------------------------
  bool currentPlayerIsDefender() const;

  //---------------------------------------------------------------------------------------------------------------------
  ///
  /// Gibt das Spielfeld mit Spieler 1 unten aus.
  ///
  //---------------------------------------------------------------------------------------------------------------------
  void printBoardWithP1OnBottom();

  //---------------------------------------------------------------------------------------------------------------------
  ///
  /// Gibt das Spielfeld mit Spieler 2 unten aus.
  ///
  //---------------------------------------------------------------------------------------------------------------------
  void printBoardWithP2OnBottom();

  //---------------------------------------------------------------------------------------------------------------------
  ///
  /// Initialisiert eine Runde mit ihrem Kopfzeilen-Header.
  ///
  //---------------------------------------------------------------------------------------------------------------------
  void initRoundWithHeader();

  //---------------------------------------------------------------------------------------------------------------------
  ///
  /// Gibt den aktuellen Zustand des Spielfelds aus.
  ///
  //---------------------------------------------------------------------------------------------------------------------
  void printBoard();

  //---------------------------------------------------------------------------------------------------------------------
  ///
  /// Verarbeitet die Kampfphase.
  ///
  //---------------------------------------------------------------------------------------------------------------------
  void processBattlePhase();

  //---------------------------------------------------------------------------------------------------------------------
  ///
  /// Legt die aktuelle Spielphase fest.
  ///
  /// @param p Phase, die gesetzt werden soll (Setup oder Battle)
  ///
  //---------------------------------------------------------------------------------------------------------------------
  void setPhase(Phase p) { currentPhase = p; }

  //---------------------------------------------------------------------------------------------------------------------
  ///
  /// Initialisiert die Rundendaten (Rollen usw.).
  ///
  //---------------------------------------------------------------------------------------------------------------------
  void initRound();

  //---------------------------------------------------------------------------------------------------------------------
  ///
  /// Gibt die Rundenzüberschrift aus.
  ///
  //---------------------------------------------------------------------------------------------------------------------
  void printRoundHeader();

  //---------------------------------------------------------------------------------------------------------------------
  ///
  /// Beendet das Spiel (setzt gameOver auf true).
  ///
  //---------------------------------------------------------------------------------------------------------------------
  void endGame() { gameOver = true; }

  //---------------------------------------------------------------------------------------------------------------------
  ///
  /// Prüft, ob das Spiel beendet ist.
  ///
  /// @return true, wenn das Spiel vorbei ist, sonst false
  ///
  //---------------------------------------------------------------------------------------------------------------------
  bool isGameOver() const { return gameOver; }

  //---------------------------------------------------------------------------------------------------------------------
  ///
  /// Behandelt direkten Schaden für den aktuellen Gegner (wenn keine Verteidiger vorhanden sind).
  ///
  /// @param damage Schaden, der zugefügt werden soll
  ///
  /// @return true, wenn der Treffer erfolgreich angewendet wurde
  ///
  //---------------------------------------------------------------------------------------------------------------------
  bool handleDirectHit(int damage);

  //---------------------------------------------------------------------------------------------------------------------
  ///
  /// Behandelt direkten Schaden für den Angreifer (wenn der Verteidiger keine Karten hat).
  ///
  /// @param damage Schaden, der zugefügt werden soll
  ///
  /// @return true, wenn der Treffer erfolgreich angewendet wurde
  ///
  //---------------------------------------------------------------------------------------------------------------------
  bool handleDirectHitToAttacker(int damage);

  //---------------------------------------------------------------------------------------------------------------------
  ///
  /// Prüft und verarbeitet alle möglichen direkten Treffer auf beiden Seiten.
  ///
  //---------------------------------------------------------------------------------------------------------------------
  void checkAndHandleAllDirectHits();

  //---------------------------------------------------------------------------------------------------------------------
  ///
  /// Gibt die Referenz auf den Spieler mit der angegebenen ID zurück.
  ///
  /// @param id Spieler-ID (1 oder 2)
  ///
  /// @return Referenz auf den entsprechenden Spieler
  ///
  //---------------------------------------------------------------------------------------------------------------------
  Player &getPlayerById(int id);

private:
  GameConfigParser cfg;
  MessageConfigParser msgs;
  CardFactory factory;
  Deck deck1, deck2;
  Player p1, p2;
  Board board;
  int roundNumber;
  Phase currentPhase;
  bool boardPrinting;
  int currentPlayerId = 1;

  // Zeiger auf Angreifer/Verteidiger für DONE-Logik
  Player *attacker;
  Player *defender;

  GameResult result = GameResult::None;
  std::string gameConfigPath;

  void printWelcome();

  void promptPlayer();

  bool gameOver = false;

  void writeResultToConfig();
};
