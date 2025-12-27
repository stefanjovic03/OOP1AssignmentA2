// --------------------------- CommandHandler.hpp ---------------------------
//
// Diese Datei deklariert die Klasse CommandHandler.
// Sie verarbeitet alle Eingabebefehle der Spieler während des Spiels.
// Zuständig für das Einlesen, Prüfen und Weiterleiten der Befehle.
//
// Gruppe: 051
//
// Autor: Miloš Đukarić, Florian Kerman, Stefan Jović
// --------------------------------------------------------------------------
#pragma once

#include <string>
#include "Game.hpp"

// -------------------------------------------------------------
// CommandHandler: verarbeitet Spielbefehle der Spieler.
// -------------------------------------------------------------
class CommandHandler
{
public:
  // -------------------------------------------------------------
  //
  // Verarbeitet einen Spielbefehl (Text-Eingabe).
  // Prüft Eingabe und übergibt sie an die Spiellogik.
  //
  // @param input Rohtext der Eingabe
  // @param game  Referenz auf die aktuelle Game-Instanz
  //
  // @return true, um das Spiel fortzusetzen; false bei "quit"
  //
  // -------------------------------------------------------------
  static bool process(const std::string &input, Game &game);

private:
  static bool handleQuit(const std::string &input, Game &game);

  static bool handleDone(const std::string &input, Game &game);

  static bool handleInfo(const std::string &input, Game &game);

  static bool handleHelp(const std::string &input, Game &game);

  static bool handleBoard(const std::string &input, Game &game);

  static bool handleStatus(const std::string &input, Game &game);

  static bool handleGraveyard(const std::string &input, Game &game);

  static bool handleCreature(const std::string &input, Game &game);

  static bool handleBattle(const std::string &input, Game &game);

  static bool handleHand(const std::string &input, Game &game);

  static bool handleRedraw(const std::string &input, Game &game);

  static bool handleSpell(const std::string &input, Game &game);

  static bool handleRemoveTrait(const std::string& input, Game& game);

  static bool printUnknownCommand(const std::string &input, Game &game);
};
