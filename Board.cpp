//---------------------------------------------------------------------------------------------------------------------
//
// Diese Datei implementiert die Klasse Board, welche für das Ausgeben des Spielfelds,
// den Zugriff auf spezifische Zonen sowie die Überprüfung der Belegung einzelner Plätze zuständig ist.
// Sie bietet eine visuelle Darstellung der Spielfeld und Kampfzonen beider Spieler.
//
// Gruppe: 051
//
// Autor: Miloš Đukarić, Florian Kerman, Stefan Jović
//---------------------------------------------------------------------------------------------------------------------

#include "Board.hpp"
#include <iostream>

using namespace std;

//---------------------------------------------------------------------------------------------------------------------
///
/// Konstruktor für die Klasse Board. Initialisiert das Druck-Flag
/// und setzt die Standardbezeichner für die Zonen des Angreifers und Verteidigers.
///
//---------------------------------------------------------------------------------------------------------------------
Board::Board()
  : printing(true) // Standardmäßig ist das Ausgeben des Spielfelds aktiviert
    , defField('F') // Feldzonen-Markierung für den Verteidiger
    , defBattle('B') // Kampfzonen-Markierung für den Verteidiger
    , atkField('F') // Feldzonen-Markierung für den Angreifer
    , atkBattle('B') // Kampfzonen-Markierung für den Angreifer
{
}

//---------------------------------------------------------------------------------------------------------------------
///
/// Aktiviert oder deaktiviert die automatische Ausgabe des Spielfelds während des Spiels.
///
/// @param enabled Wenn true, wird das Spielfeld ausgegeben; andernfalls nicht.
///
//---------------------------------------------------------------------------------------------------------------------
void Board::setPrinting(bool enabled)
{
  // Schaltet das automatische Anzeigen des Spielfelds ein oder aus
  printing = enabled;
}

//---------------------------------------------------------------------------------------------------------------------
///
/// Zeigt das aktuelle Spielfeld für die angegebene Runde an.
/// Feld- und Kampfzonen beider Spieler werden angezeigt – aus Sicht des Angreifers.
///
/// @param roundNumber Rundennummer, um die Ausrichtung der Spieler zu bestimmen.
///
//---------------------------------------------------------------------------------------------------------------------
void Board::print(int roundNumber) const
{
  if (!printing) return; // Überspringen, wenn das Ausgeben deaktiviert ist

  bool p1OnBottom = (roundNumber == 1 || roundNumber == 4 || roundNumber == 5 ||
                     roundNumber == 8 || roundNumber == 9 || roundNumber == 12 ||
                     roundNumber == 13 || roundNumber == 16 || roundNumber == 17 ||
                     roundNumber == 20 || roundNumber == 21 || roundNumber == 24);

  // Zonen je nach Angreifer (unten) dynamisch zuweisen
  const Zone &topField = p1OnBottom ? defField : atkField;
  const Zone &topBattle = p1OnBottom ? defBattle : atkBattle;
  const Zone &bottomField = p1OnBottom ? atkField : defField;
  const Zone &bottomBattle = p1OnBottom ? atkBattle : defBattle;

  int topPlayerId;
  int bottomPlayerId;

  if (roundNumber == 1 || roundNumber == 4 || roundNumber == 5 ||
      roundNumber == 8 || roundNumber == 9 || roundNumber == 12 ||
      roundNumber == 13 || roundNumber == 16 || roundNumber == 17 ||
      roundNumber == 20 || roundNumber == 21 || roundNumber == 24)
  {
    topPlayerId = 2;
    bottomPlayerId = 1;
  }
  else
  {
    topPlayerId = 1;
    bottomPlayerId = 2;
  };


  // --- Linie für den oberen (Verteidiger-)Spieler ---
  cout
      << "================================== DEFENDER: PLAYER "
      << topPlayerId
      << " ===================================\n";

  // --- Feldzone des Verteidigers (7 Plätze nebeneinander) ---
  topField.printZone();

  // --- Trennlinie zwischen Feld- und Kampfzone ---
  cout
      << "===[---------]=[---------]=[---------]=[---------]"
      "=[---------]=[---------]=[---------]===\n";

  // --- Kampfzone des Verteidigers ---
  topBattle.printZone();

  // --- Reihenmarkierungen zwischen Kampfzonen von Verteidiger und Angreifer ---
  cout
      << "~~~[~~~ 1 ~~~]~[~~~ 2 ~~~]~[~~~ 3 ~~~]"
      "~[~~~ 4 ~~~]~[~~~ 5 ~~~]~[~~~ 6 ~~~]~[~~~ 7 ~~~]~~~\n";

  // --- Kampfzone des Angreifers ---
  bottomBattle.printZone();

  // --- Trennlinie zwischen Kampf- und Feldzone ---
  cout
      << "===[---------]=[---------]=[---------]=[---------]"
      "=[---------]=[---------]=[---------]===\n";

  // --- Feldzone des Angreifers ---
  bottomField.printZone();

  // --- Linie für den unteren (Angreifer-)Spieler ---
  cout
      << "================================== ATTACKER: PLAYER "
      << bottomPlayerId
      << " ===================================\n";
}

//---------------------------------------------------------------------------------------------------------------------
///
/// Gibt Zugriff auf die Zonen des Verteidigers und Angreifers (Feld und Kampf).
///
/// @return Referenz auf die jeweilige Zone.
//---------------------------------------------------------------------------------------------------------------------
Zone &Board::defenderField() { return defField; }
Zone &Board::defenderBattle() { return defBattle; }
Zone &Board::attackerField() { return atkField; }
Zone &Board::attackerBattle() { return atkBattle; }


//---------------------------------------------------------------------------------------------------------------------
///
/// Prüft, ob ein bestimmter Platz in der Feldzone des angegebenen Spielers belegt ist.
///
/// @param playerId ID des Spielers (1 = Angreifer, 2 = Verteidiger)
/// @param slot Name des zu prüfenden Platzes (z. B. "A1", "B3")
///
/// @return true, wenn der Platz belegt ist; sonst false.
//---------------------------------------------------------------------------------------------------------------------
bool Board::isFieldSlotOccupied(int playerId, const std::string &slot) const
{
  const Zone &zone = (playerId == 1) ? atkField : defField;
  return zone.isOccupied(slot);
}
