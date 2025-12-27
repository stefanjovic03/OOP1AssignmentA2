// --------------------------- SpellCard.hpp ---------------------------
//
// Deklaration der SpellCard-Klasse: eine Unterklasse von Card, die Zaubersprüche repräsentiert.
// Zauber werden je nach Verhalten in General, Target oder Graveyard eingeteilt.
//
// Gruppe: 051
//
// Autor: Miloš Đukarić, Florian Kerman, Stefan Jović
// ------------------------------------------------------------------------
#ifndef SPELLCARD_HPP
#define SPELLCARD_HPP

#include "Card.hpp"
#include <iostream>

using namespace std; // zur besseren Lesbarkeit Symbole aus std übernehmen

//---------------------------------------------------------------------------------------------------------------------
///
/// Enum-Klasse für verschiedene Zauberarten.
///
/// - General   → einmaliger Effekt, kein Ziel erforderlich
/// - Target    → richtet sich an eine bestimmte Karte oder Spieler
/// - Graveyard → wirkt auf Karten im Friedhof
///
//---------------------------------------------------------------------------------------------------------------------
enum class SpellType
{
  General, ///< einmaliger Effekt ohne Ziel
  Target, ///< Effekt auf bestimmte Karte oder Spieler gerichtet
  Graveyard ///< Effekt betrifft Friedhofskarten
};

//---------------------------------------------------------------------------------------------------------------------
///
/// Konkrete Kartenklasse für Zaubersprüche. Erbt von Card.
/// Zauber haben keine permanenten Werte und gehören zu einer der drei Kategorien.
///
/// Wird in Zauberbefehlen und Effektlogik verwendet.
///
//---------------------------------------------------------------------------------------------------------------------
class SpellCard : public Card
{
protected:
  SpellType spellType; ///< Typ des Zaubers

public:
  //---------------------------------------------------------------------------------------------------------------------
  ///
  /// Konstruktor für SpellCard mit ID, Name, Manakosten und Zaubertyp.
  ///
  /// @param id         Eindeutige Karten-ID (Großbuchstaben, 5 Zeichen)
  /// @param name       Anzeigename des Zaubers
  /// @param manaCost   Mana, das zum Ausspielen benötigt wird (-1 bei variablen Kosten)
  /// @param spellType  Kategorie des Zaubers (General, Target oder Graveyard)
  ///
  //---------------------------------------------------------------------------------------------------------------------
  SpellCard(const string &id,
            const string &name,
            int manaCost,
            SpellType spellType)
    : Card(id, name, manaCost, CardType::Spell)
      , spellType(spellType)
  {
  }

  //---------------------------------------------------------------------------------------------------------------------
  ///
  /// Gibt den Typ des Zaubers zurück.
  ///
  /// @return SpellType (General, Target oder Graveyard)
  ///
  //---------------------------------------------------------------------------------------------------------------------
  SpellType getSpellType() const { return spellType; }

  //---------------------------------------------------------------------------------------------------------------------
  ///
  /// Setzt die Werte der Karte zurück. Für Zauber nicht notwendig.
  ///
  //---------------------------------------------------------------------------------------------------------------------
  void resetStats() override
  {
    // Zauber haben keine Zustände, die zurückgesetzt werden müssen
  }

  //---------------------------------------------------------------------------------------------------------------------
  ///
  /// Gibt die Zauberkarte im ASCII-Stil aus.
  /// Beinhaltet formatierte Manakosten, Traits-Zeile bleibt leer.
  ///
  //---------------------------------------------------------------------------------------------------------------------
  void printCardDetails() const override
  {
    // Manakosten formatieren (XX für variable Kosten)
    string manaStr = (manaCost == -1) ? "XX" : to_string(manaCost);
    while (manaStr.length() < 2)
    {
      manaStr = "0" + manaStr;
    }

    // ID wird als Großbuchstaben mit Länge 5 angenommen
    string cardID = id;

    // ASCII-Ausgabe
    cout << " _____M" << manaStr << endl;
    cout << "| " << cardID << " |" << endl;
    cout << "|       |" << endl;
    cout << " _______" << endl;
  }
};

#endif // SPELLCARD_HPP
