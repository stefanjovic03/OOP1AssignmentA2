// --------------------------- Board.hpp ---------------------------
//
// Diese Datei deklariert die Klasse Board, die vier Zonen verwaltet
// (Feld und Kampf für Angreifer und Verteidiger) und das Spielfeld anzeigt.
// Außerdem bietet sie Hilfsmethoden zur Prüfung belegter Plätze.
//
// Gruppe: 051
//
// Autor: Miloš Đukarić, Florian Kerman, Stefan Jović
// -----------------------------------------------------------------

#pragma once

#include "Zone.hpp"
#include <iostream>

class Board
{
public:
  // -------------------------------------------------------------
  //
  // Erstellt ein neues Board mit aktivierter Ausgabe
  // und initialisiert alle vier Zonen (Feld & Kampf beider Spieler).
  //
  // -------------------------------------------------------------
  Board();

  // -------------------------------------------------------------
  //
  // Aktiviert oder deaktiviert die automatische Anzeige des Spielfelds.
  //
  // @param enabled Wenn true, wird das Spielfeld angezeigt; sonst nicht.
  //
  // -------------------------------------------------------------
  void setPrinting(bool enabled);

  // -------------------------------------------------------------
  //
  // Zeigt den aktuellen Zustand des Spielfelds für die angegebene Runde an.
  // Bestimmt, welcher Spieler oben oder unten dargestellt wird.
  //
  // @param roundNumber Rundennummer zur Festlegung der Darstellung.
  //
  // -------------------------------------------------------------
  void print(int roundNumber) const;

  // -------------------------------------------------------------
  //
  // Prüft, ob ein bestimmter Platz in der Feldzone eines Spielers belegt ist.
  //
  // @param playerId Spieler-ID (1 oder 2).
  // @param slot     Name des Platzes (z. B. "A1", "B3").
  //
  // @return true, wenn der Platz belegt ist; sonst false.
  //
  // -------------------------------------------------------------
  bool isFieldSlotOccupied(int playerId, const std::string &slot) const;

  // -------------------------------------------------------------
  //
  // Zugriff auf die vier Spielfeldzonen (Feld & Kampf).
  //
  // @return Referenz auf die jeweilige Zone.
  //
  // -------------------------------------------------------------
  Zone &defenderField();

  Zone &defenderBattle();

  Zone &attackerField();

  Zone &attackerBattle();

private:
  bool printing;
  Zone defField;
  Zone defBattle;
  Zone atkField;
  Zone atkBattle;
};
