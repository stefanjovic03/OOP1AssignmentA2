// --------------------------- CreatureCard.hpp ---------------------------
//
// Diese Datei definiert die Klasse CreatureCard, die von der Basisklasse Card
// erbt und Kreaturen mit Lebenspunkten, Angriff und Eigenschaften wie Haste,
// Lifesteal, Undying usw. beschreibt. Beinhaltet auch das Trait-Enum und Hilfsfunktionen.
//
// Gruppe: 051
//
// Autor: Miloš Đukarić, Florian Kerman, Stefan Jović
// ------------------------------------------------------------------------
#ifndef CREATURECARD_HPP
#define CREATURECARD_HPP

#include "Card.hpp"
#include <vector>
#include <algorithm>
#include <iostream>
#include <iomanip>

using namespace std; // zur besseren Lesbarkeit Symbole aus std übernehmen

//-----------------------------------------------------------------------------
// Trait: Flags, die besondere Fähigkeiten oder Zustände von Kreaturenkarten anzeigen
//-----------------------------------------------------------------------------
enum class Trait
{
  Brutal, // verursacht zusätzlichen Schaden
  Challenger, // zwingt Gegner zur Blockade
  FirstStrike, // greift vor dem Verteidiger an
  Haste, // kann sofort angreifen
  Lifesteal, // heilt den Spieler bei Schaden
  Poisoned, // vergiftet das Ziel
  Regenerate, // stellt Leben nach Zerstörung wieder her
  Temporary, // wirkt nur für kurze Zeit
  Undying, // kehrt nach Zerstörung mit 1 HP zurück
  Venomous // vergiftet beim Angriff
};

// -------------------------------------------------------------
// Wandelt einen Trait-Wert als String um
// -------------------------------------------------------------
inline std::string traitToString(Trait t)
{
  switch (t)
  {
    case Trait::Brutal: return "Brutal";
    case Trait::Challenger: return "Challenger";
    case Trait::FirstStrike: return "First Strike";
    case Trait::Haste: return "Haste";
    case Trait::Lifesteal: return "Lifesteal";
    case Trait::Poisoned: return "Poisoned";
    case Trait::Regenerate: return "Regenerate";
    case Trait::Temporary: return "Temporary";
    case Trait::Undying: return "Undying";
    case Trait::Venomous: return "Venomous";
    default: return "";
  }
}

// -------------------------------------------------------------
// CreatureCard: repräsentiert eine Creature-Karte mit Traits, Angriff und Lebenspunkten
// -------------------------------------------------------------
class CreatureCard : public Card
{
protected:
  int baseATK;
  int baseHP;
  int curATK;
  int curHP;
  vector<Trait> baseTraits;
  vector<Trait> traits;
  int summonedRound;
  int lastFieldIndex = -1;
  int lastFieldOwner = -1;
  bool resurrected = false;

public:
  // -------------------------------------------------------------
  //
  // Konstruktor für eine CreatureCard
  //
  // @param id          Card ID
  // @param name        Name der Karte
  // @param manaCost    Mana-Kosten
  // @param baseATK     Basisangriffswert
  // @param baseHP      Basislebenspunkte
  // @param baseTraits  Anfangs-Traits der Kreatur
  //
  // -------------------------------------------------------------
  CreatureCard(
    const string &id,
    const string &name,
    int manaCost,
    int baseATK,
    int baseHP,
    const vector<Trait> &baseTraits
  )
    : Card(id, name, manaCost, CardType::Creature)
      , baseATK(baseATK)
      , baseHP(baseHP)
      , curATK(baseATK)
      , curHP(baseHP)
      , baseTraits(baseTraits)
      , traits(baseTraits)
      , summonedRound(-1)
  {
  }

  // --------------------------------------------------------------------------
  // Entfernt alle Vorkommen des angegebenen Traits von der Creature.
  //
  // @param trait Der Trait, der aus der aktuellen Liste entfernt wird
  // --------------------------------------------------------------------------
  void removeTrait(Trait trait)
  {
    traits.erase(std::remove(traits.begin(), traits.end(), trait), traits.end());
  }

  // Gibt eine sortierte Zeichenkette mit einstelligen Trait-Kürzeln zurück (max. 5 Zeichen; das 5. ist '+' bei Überlauf)
  string getTraitsString() const
  {
    vector<char> traitLetters;
    for (Trait t: traits)
    {
      switch (t)
      {
        case Trait::Brutal: traitLetters.push_back('B');
          break;
        case Trait::Challenger: traitLetters.push_back('C');
          break;
        case Trait::FirstStrike: traitLetters.push_back('F');
          break;
        case Trait::Haste: traitLetters.push_back('H');
          break;
        case Trait::Lifesteal: traitLetters.push_back('L');
          break;
        case Trait::Poisoned: traitLetters.push_back('P');
          break;
        case Trait::Regenerate: traitLetters.push_back('R');
          break;
        case Trait::Temporary: traitLetters.push_back('T');
          break;
        case Trait::Undying: traitLetters.push_back('U');
          break;
        case Trait::Venomous: traitLetters.push_back('V');
          break;
      }
    }

    sort(traitLetters.begin(), traitLetters.end());

    string result;
    for (size_t i = 0; i < min<size_t>(5, traitLetters.size()); ++i)
    {
      result += traitLetters[i];
    }
    if (traitLetters.size() > 5)
    {
      result[4] = '+';
    }

    return result;
  }

  const std::vector<Trait> &getBaseTraits() const
  {
    return baseTraits;
  }


  const std::vector<Trait> &getTraits() const
  {
    return traits;
  }

  // --------------------------------------------------------------------------
  // Setzt den letzten Feld-Index, in dem sich diese Creature befand.
  //
  // @param index Index im Spielfeldbereich (0–6)
  // --------------------------------------------------------------------------
  void setLastFieldIndex(int index)
  {
    lastFieldIndex = index;
  }

  // --------------------------------------------------------------------------
  // Überprüft, ob diese Creature durch Undying wiederbelebt wurde.
  //
  // @return true, wenn wiederbelebt, sonst false
  // --------------------------------------------------------------------------
  bool isResurrected() const { return resurrected; }

  // Markiert diese Creature als wiederbelebt (normalerweise durch Undying).
  void markResurrected() { resurrected = true; }

  // --------------------------------------------------------------------------
  // Gibt den Index des letzten Feldslots zurück, den die Creature besetzt hat.
  //
  // @return Feld-Index (0–6), oder -1 wenn nicht gesetzt
  // --------------------------------------------------------------------------
  int getLastFieldIndex() const
  {
    return lastFieldIndex;
  }

  // --------------------------------------------------------------------------
  // Setzt die Spieler-ID des letzten Feldes, in dem sich die Creature befand.
  //
  // @param id Spieler-ID (1 oder 2)
  // --------------------------------------------------------------------------
  void setLastFieldOwner(int id)
  {
    lastFieldOwner = id;
  }

  // --------------------------------------------------------------------------
  // Gibt die ID des Spielers zurück, der zuletzt diese Karte auf dem Feld hatte.
  //
  // @return Spieler-ID (1 oder 2), oder -1 wenn nicht gesetzt
  // --------------------------------------------------------------------------
  int getLastFieldOwner() const
  {
    return lastFieldOwner;
  }

  // --------------------------------------------------------------------------
  // Gibt den aktuellen Angriffswert der Creature zurück.
  //
  // @return Aktueller Angriffswert
  // --------------------------------------------------------------------------
  int getCurrentATK() const
  {
    return curATK;
  }

  // --------------------------------------------------------------------------
  // Gibt den aktuellen Lebenspunktwert (HP) der Creature zurück.
  //
  // @return Aktuelle HP
  // --------------------------------------------------------------------------
  int getCurrentHP() const
  {
    return curHP;
  }

  // --------------------------------------------------------------------------
  // Gibt den Basis-Angriffswert (ATK) der Creature zurück.
  //
  // @return Basis-Angriff
  // --------------------------------------------------------------------------
  int getBaseATK() const
  {
    return baseATK;
  }

  // --------------------------------------------------------------------------
  // Gibt den Basis-Lebenswert (HP) der Creature zurück.
  //
  // @return Basis-HP
  // --------------------------------------------------------------------------
  int getBaseHP() const
  {
    return baseHP;
  }

  // --------------------------------------------------------------------------
  // Alias für getCurrentATK().
  //
  // @return Aktueller Angriffswert
  // --------------------------------------------------------------------------
  int getAttack() const
  {
    return curATK;
  }

  // --------------------------------------------------------------------------
  // Alias für getCurrentHP().
  //
  // @return Current HP
  // --------------------------------------------------------------------------
  int getHealth() const
  {
    return curHP;
  }

  // --------------------------------------------------------------------------
  // Prüft, ob die Creature einen bestimmten Trait besitzt.
  //
  // @param t Trait, nach dem gesucht wird
  // @return true, wenn vorhanden; sonst false
  // --------------------------------------------------------------------------
  bool hasTrait(Trait t) const
  {
    return std::find(traits.begin(), traits.end(), t) != traits.end();
  }

  // --------------------------------------------------------------------------
  // Setzt die Rundenummer, in der die Creature beschworen wurde.
  //
  // @param round Aktuelle Rundenummer
  // --------------------------------------------------------------------------
  void setSummonedRound(int round)
  {
    summonedRound = round;
  }

  // --------------------------------------------------------------------------
  // Fügt der Creature Schaden zu, indem ihre Gesundheit reduziert wird.
  //
  // @param amount Schadenshöhe
  // --------------------------------------------------------------------------
  void takeDamage(int amount)
  {
    curHP -= amount;
    if (curHP < 0)
    {
      curHP = 0;
    }
  }

  // --------------------------------------------------------------------------
  // Gibt die Rundenzahl zurück, in der diese Creature beschworen wurde.
  //
  // @return Rundenzahl
  // --------------------------------------------------------------------------
  int getSummonedRound() const
  {
    return summonedRound;
  }

  // --------------------------------------------------------------------------
  // Setzt den aktuellen Angriff, die Gesundheit und Traits der Creature 
  // auf die ursprünglichen Werte zurück.
  // Wird aufgerufen, wenn die Creature ins Spiel kommt oder wiederbelebt wird.
  // --------------------------------------------------------------------------
  void resetStats() override
  {
    curATK = baseATK;
    curHP = baseHP;
    traits = baseTraits;
  }

  // --------------------------------------------------------------------------
  // Fügt der Creature einen Trait hinzu, wenn sie ihn noch nicht hat.
  //
  // @param t Trait, der hinzugefügt werden soll
  // --------------------------------------------------------------------------
  void addTrait(Trait t)
  {
    if (!hasTrait(t))
    {
      traits.push_back(t);
    }
  }

  // --------------------------------------------------------------------------
  // Erhöht den aktuellen Angriffswert der Creature.
  //
  // @param amount Wert, um den erhöht wird
  // --------------------------------------------------------------------------
  void increaseAttack(int amount)
  {
    curATK += amount;
  }

  // --------------------------------------------------------------------------
  // Erhöht den aktuellen Lebenswert der Creature.
  //
  // @param amount Wert, um den erhöht wird
  // --------------------------------------------------------------------------
  void increaseHealth(int amount)
  {
    curHP += amount;
  }

  // --------------------------------------------------------------------------
  // Verringert den aktuellen Lebenswert der Creature, aber nicht unter null.
  //
  // @param amount Wert, der abgezogen wird
  // --------------------------------------------------------------------------
  void decreaseHealth(int amount)
  {
    curHP -= amount;
    if (curHP < 0)
    {
      curHP = 0;
    }
  }

  // --------------------------------------------------------------------------
  // Setzt den aktuellen Lebenswert der Creature auf einen bestimmten Wert.
  //
  // @param hp Neuer Lebenswert
  // --------------------------------------------------------------------------
  void setHealth(int hp)
  {
    curHP = hp;
  }

  // --------------------------------------------------------------------------
  // Entfernt das erste Trait aus der Liste der Traits der Creature
  // (alphabetisch nach Trait-Namen sortiert).
  // --------------------------------------------------------------------------
  void removeFirstTraitAlphabetically()
  {
    if (!traits.empty())
    {
      sort(traits.begin(), traits.end(), [](Trait a, Trait b)
      {
        return traitToString(a) < traitToString(b);
      });
      traits.erase(traits.begin());
    }
  }

  // --------------------------------------------------------------------------
  // Gibt alle wichtigen Informationen der Karte aus (ID, Traits, Mana, Angriff, Leben).
  // Wird verwendet, um die Karte im ASCII-Board-Format darzustellen.
  // --------------------------------------------------------------------------
  void printCardDetails() const override
  {
    string manaStr = (manaCost == -1) ? "XX" : to_string(manaCost);
    while (manaStr.length() < 2)
    {
      manaStr = "0" + manaStr;
    }

    string atkStr = (curATK == -1) ? "XX" : to_string(curATK);
    while (atkStr.length() < 2)
    {
      atkStr = "0" + atkStr;
    }

    string hpStr = (curHP == -1) ? "XX" : to_string(curHP);
    while (hpStr.length() < 2)
    {
      hpStr = "0" + hpStr;
    }

    string traitLetters = getTraitsString();
    while (traitLetters.length() < 5)
    {
      traitLetters += " ";
    }

    string cardID = id;

    cout << " _____M" << manaStr << endl;
    cout << "| " << cardID << " |" << endl;
    cout << "| " << traitLetters << " |" << endl;
    cout << "A" << atkStr << "___H" << hpStr << endl;
  }
};

#endif // CREATURECARD_HPP