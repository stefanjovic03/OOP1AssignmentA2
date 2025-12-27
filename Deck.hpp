// --------------------------- Deck.hpp ---------------------------
//
// Diese Datei deklariert die Deck-Klasse, die ein Spielerdeck verwaltet.
// Sie ermöglicht das Laden von Karten, Ziehen von Karten und das
// Überprüfen, wie viele Karten noch übrig sind.
//
// Gruppe: 051
//
// Autor: Miloš Đukarić, Florian Kerman, Stefan Jović
// --------------------------------------------------------------------------
#pragma once

#include <vector>
#include <memory>
#include <string>
#include "Card.hpp"

class CardFactory;

// --------------------------------------------------------------------------
// Deck: Repräsentiert ein Deck mit Ziehfunktion.
// --------------------------------------------------------------------------
class Deck
{
public:
  // ----------------------------------------------------------------------
  // Standard-Konstruktor. Erstellt ein leeres Deck.
  // ----------------------------------------------------------------------
  Deck() = default;

  // ----------------------------------------------------------------------
  // Lädt eine Liste von Karten-IDs ins Deck mit Hilfe der CardFactory.
  // Setzt den internen Ziehzeiger auf den Anfang.
  //
  // @param cardIDs Vektor mit Karten-IDs
  // @param factory Referenz auf die CardFactory zur Kartenerstellung
  // ----------------------------------------------------------------------
  void loadFromIDs(const std::vector<std::string> &cardIDs, CardFactory &factory);

  // ----------------------------------------------------------------------
  // Zieht die nächste Karte aus dem Deck.
  //
  // @return shared_ptr<Card> wenn vorhanden, sonst nullptr
  // ----------------------------------------------------------------------
  std::shared_ptr<Card> draw();

  // ----------------------------------------------------------------------
  // Prüft, ob das Deck leer ist (keine Karten mehr).
  //
  // @return true wenn leer, sonst false
  // ----------------------------------------------------------------------
  bool isEmpty() const;

  // ----------------------------------------------------------------------
  // Gibt die Anzahl der verbleibenden Karten zurück.
  //
  // @return Anzahl der Karten (size_t)
  // ----------------------------------------------------------------------
  size_t remaining() const;

  // ----------------------------------------------------------------------
  // Gibt Lesezugriff auf alle geladenen Karten zurück (für Player-Setup).
  //
  // @return Konstanter Verweis auf Vektor von shared_ptr<Card>
  // ----------------------------------------------------------------------
  const std::vector<std::shared_ptr<Card> > &getCards() const;

private:
  std::vector<std::shared_ptr<Card> > cards;
  size_t currentIndex = 0;
};
