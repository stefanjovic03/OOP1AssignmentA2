// --------------------------- Player.cpp ---------------------------
//
// Implementierung der Player-Klasse zur Verwaltung von Hand, Deck, Friedhof, Mana und kartenbezogener Logik.
//
// Gruppe: 051
//
// Autor: Miloš Đukarić, Florian Kerman, Stefan Jović
// ------------------------------------------------------------------------
#include "Player.hpp"
#include "Deck.hpp"
#include "CreatureCard.hpp"
#include "Card.hpp"

#include <algorithm>
#include <iostream>
#include <iomanip>
#include <sstream>

using namespace std; // zur besseren Lesbarkeit Symbole aus std übernehmen

//---------------------------------------------------------------------------------------------------------------------
///
/// Erstellt ein Spielerobjekt mit gegebener ID, Start-Lebenspunkten und Start-Mana.
///
/// @param playerId Die Spieler-ID (1 oder 2)
/// @param startHealth Startwert der Lebenspunkte
/// @param manaPoolStart Startwert für Mana und Manapool
///
//---------------------------------------------------------------------------------------------------------------------
Player::Player(int playerId, int startHealth, int manaPoolStart)
  : id(playerId)
    , health(startHealth)
    , mana(manaPoolStart)
    , manaPoolSize(manaPoolStart)
    , redrawEnabled(true)
    , graveyard()
{
}

//---------------------------------------------------------------------------------------------------------------------
///
/// Setzt das Deck des Spielers von einem externen Deck-Objekt (kopiert Zeiger).
///
/// @param d Das Deck, aus dem Karten kopiert werden
///
//---------------------------------------------------------------------------------------------------------------------
void Player::setDeck(Deck &d)
{
  deck.clear();
  for (auto &ptr: d.getCards())
  {
    deck.push_back(ptr); // shared_ptr<Card>
  }
}

//---------------------------------------------------------------------------------------------------------------------
int Player::getId() const { return id; }
int Player::getHealth() const { return health; }
int Player::getMana() const { return mana; }
int Player::getManaPoolSize() const { return manaPoolSize; }
size_t Player::getDeckRemaining() const { return deck.size(); }
//---------------------------------------------------------------------------------------------------------------------

//---------------------------------------------------------------------------------------------------------------------
///
/// Zieht eine Karte vom Deck und legt sie auf die Hand.
/// Wenn das Deck leer ist, passiert nichts.
///
//---------------------------------------------------------------------------------------------------------------------
void Player::drawCard()
{
  if (!deck.empty())
  {
    std::shared_ptr<Card> top = deck.front();
    deck.erase(deck.begin());
    hand.push_back(top);
  }
}

//---------------------------------------------------------------------------------------------------------------------
///
/// Zieht mehrere Karten vom Deck.
///
/// @param n Anzahl der Karten, die gezogen werden sollen
///
//---------------------------------------------------------------------------------------------------------------------
void Player::drawMultiple(int n)
{
  for (int i = 0; i < n; ++i)
  {
    drawCard();
  }
}

//---------------------------------------------------------------------------------------------------------------------
///
/// Sucht nach einer Karte in der Hand anhand der ID (nicht case-sensitiv).
///
/// @param id Die Karten-ID
/// @return Zeiger auf die Karte, wenn gefunden, sonst nullptr
///
//---------------------------------------------------------------------------------------------------------------------
Card *Player::findCardInHandById(const std::string &id)
{
  std::string upperId = id;
  std::transform(upperId.begin(), upperId.end(), upperId.begin(), ::toupper);

  for (const auto &c: hand)
  {
    std::string cardId = c->getID();
    std::transform(cardId.begin(), cardId.end(), cardId.begin(), ::toupper);
    if (cardId == upperId)
    {
      return c.get();
    }
  }
  return nullptr;
}

//---------------------------------------------------------------------------------------------------------------------
///
/// Prüft, ob der Spieler ein Redraw machen darf.
///
/// @return true, wenn Redraw erlaubt ist
///
//---------------------------------------------------------------------------------------------------------------------
bool Player::canRedraw() const
{
  return redrawEnabled && hand.size() >= 2;
}

//---------------------------------------------------------------------------------------------------------------------
///
/// Deaktiviert die Redraw-Funktion für diesen Spieler.
///
//---------------------------------------------------------------------------------------------------------------------
void Player::disableRedraw()
{
  redrawEnabled = false;
}

//---------------------------------------------------------------------------------------------------------------------
///
/// Gibt alle Karten aus der Hand zurück ans Ende des Decks.
///
//---------------------------------------------------------------------------------------------------------------------
void Player::returnHandToBottomOfDeck()
{
  for (auto &card: hand)
  {
    deck.push_back(card);
  }
  hand.clear();
}

//---------------------------------------------------------------------------------------------------------------------
///
/// Führt ein Redraw aus: Hand zurück ins Deck, dann eine Karte weniger ziehen.
/// Wird übersprungen, wenn Redraw nicht erlaubt ist.
///
//---------------------------------------------------------------------------------------------------------------------
void Player::performRedraw()
{
  if (!canRedraw()) return;

  int original = static_cast<int>(hand.size());
  returnHandToBottomOfDeck();
  drawMultiple(original - 1);
}

//---------------------------------------------------------------------------------------------------------------------
///
/// Entfernt eine bestimmte Karte aus der Hand (Zeiger-Vergleich).
///
/// @param card Zeiger auf die zu entfernende Karte
///
//---------------------------------------------------------------------------------------------------------------------
void Player::removeCardFromHand(Card *card)
{
  auto it = std::find_if(hand.begin(), hand.end(),
                         [card](const shared_ptr<Card> &ptr)
                         {
                           return ptr.get() == card;
                         });
  if (it != hand.end())
  {
    hand.erase(it);
  }
}

//---------------------------------------------------------------------------------------------------------------------
///
/// Zieht Mana vom aktuellen Manapool des Spielers ab.
///
/// @param amount Menge an Mana
///
//---------------------------------------------------------------------------------------------------------------------
void Player::subtractMana(int amount)
{
  mana -= amount;
}

//---------------------------------------------------------------------------------------------------------------------
///
/// Fügt eine Kreaturenkarte dem Friedhof hinzu.
///
/// @param creature Zeiger auf die Kreaturenkarte
///
//---------------------------------------------------------------------------------------------------------------------
void Player::addToGraveyard(std::shared_ptr<CreatureCard> creature)
{
  graveyard.push_back(creature);
}

//---------------------------------------------------------------------------------------------------------------------
///
/// Fügt eine Karte zur Hand hinzu.
///
/// @param card Shared Pointer zur Karte
///
//---------------------------------------------------------------------------------------------------------------------
void Player::addCardToHand(std::shared_ptr<Card> card)
{
  hand.push_back(std::move(card));
}

//---------------------------------------------------------------------------------------------------------------------
///
/// Gibt Referenz auf den Friedhof zurück (veränderbar).
///
/// @return Referenz auf Vektor von Kreaturenzeigern
///
//---------------------------------------------------------------------------------------------------------------------
std::vector<std::shared_ptr<CreatureCard> > &Player::getMutableGraveyard()
{
  return graveyard;
}

//---------------------------------------------------------------------------------------------------------------------
///
/// Gibt die Hand des Spielers im ASCII-Stil aus.
///
//---------------------------------------------------------------------------------------------------------------------
void Player::printHand() const
{
  const int maxPerRow = 7;

  for (size_t i = 0; i < hand.size(); i += maxPerRow)
  {
    size_t end = min(i + maxPerRow, hand.size());

    // Mana-Kosten
    cout << "    ";
    for (size_t j = i; j < end; ++j)
    {
      int cost = hand[j]->getManaCost();
      string mc = (cost < 0) ? "XX" : (cost > 99 ? "**" : (cost < 10 ? "0" + to_string(cost) : to_string(cost)));
      cout << " _____M" << mc;
      if (j != end - 1) cout << "   ";
    }
    cout << "\n";

    // Karten-ID
    cout << "    ";
    for (size_t j = i; j < end; ++j)
    {
      cout << "| " << setw(5) << left << hand[j]->getID() << " |";
      if (j != end - 1) cout << "   ";
    }
    cout << "\n";

    // Traits oder leer
    cout << "    ";
    for (size_t j = i; j < end; ++j)
    {
      if (hand[j]->getType() == CardType::Creature)
      {
        CreatureCard *c = dynamic_cast<CreatureCard *>(hand[j].get());
        string traits = c->getTraitsString();
        traits.resize(5, ' ');
        if (traits.size() > 5) traits = traits.substr(0, 4) + "+";
        cout << "| " << traits << " |";
      }
      else
      {
        cout << "|       |";
      }
      if (j != end - 1) cout << "   ";
    }
    cout << "\n";

    // Untere Zeile (ATK/HP oder leer)
    cout << "    ";
    for (size_t j = i; j < end; ++j)
    {
      if (hand[j]->getType() == CardType::Creature)
      {
        CreatureCard *c = dynamic_cast<CreatureCard *>(hand[j].get());
        string atk = (c->getAttack() > 99)
                       ? "**"
                       : (c->getAttack() < 10 ? "0" + to_string(c->getAttack()) : to_string(c->getAttack()));
        string hp = (c->getHealth() > 99)
                      ? "**"
                      : (c->getHealth() < 10 ? "0" + to_string(c->getHealth()) : to_string(c->getHealth()));
        cout << "A" << atk << "___H" << hp;
      }
      else
      {
        cout << " _______ ";
      }
      if (j != end - 1) cout << "   ";
    }
    cout << "\n";
  }
}

//---------------------------------------------------------------------------------------------------------------------
///
/// Entfernt eine Karte aus dem Friedhof anhand der ID.
///
/// @param card Zeiger auf die zu entfernende Karte
///
//---------------------------------------------------------------------------------------------------------------------
void Player::removeFromGraveyard(std::shared_ptr<CreatureCard> card)
{
  graveyard.erase(std::remove_if(graveyard.begin(), graveyard.end(),
                                 [&](const std::shared_ptr<CreatureCard> &c)
                                 {
                                   return c->getID() == card->getID();
                                 }), graveyard.end());
}

//---------------------------------------------------------------------------------------------------------------------
///
/// Setzt die Lebenspunkte des Spielers (mindestens 0).
///
/// @param newHealth Neuer Lebenswert
///
//---------------------------------------------------------------------------------------------------------------------
void Player::setHealth(int newHealth)
{
  health = max(0, newHealth);
}

//---------------------------------------------------------------------------------------------------------------------
///
/// Setzt das aktuelle Mana (zwischen 0 und Manapoolgröße).
///
/// @param newMana Neuer Manawert
///
//---------------------------------------------------------------------------------------------------------------------
void Player::setMana(int newMana)
{
  mana = clamp(newMana, 0, manaPoolSize);
}

//---------------------------------------------------------------------------------------------------------------------
///
/// Setzt die Größe des Manapools (nicht negativ).
///
/// @param newSize Neue Poolgröße
///
//---------------------------------------------------------------------------------------------------------------------
void Player::setManaPoolSize(int newSize)
{
  manaPoolSize = max(0, newSize);
}

//---------------------------------------------------------------------------------------------------------------------
///
/// Gibt die Liste der Karten in der Hand zurück.
///
/// @return Konstante Referenz auf Hand-Vektor
///
//---------------------------------------------------------------------------------------------------------------------
const vector<shared_ptr<Card> > &Player::getHand() const
{
  return hand;
}

//---------------------------------------------------------------------------------------------------------------------
///
/// Gibt die Liste der Kreaturenkarten im Friedhof zurück.
///
/// @return Konstante Referenz auf Friedhof
///
//---------------------------------------------------------------------------------------------------------------------
const std::vector<std::shared_ptr<CreatureCard> > &Player::getGraveyard() const
{
  return graveyard;
}

std::shared_ptr<Card> Player::extractCardFromHand(Card *rawPtr)
{
  auto it = std::find_if(hand.begin(), hand.end(),
                         [rawPtr](const std::shared_ptr<Card> &c)
                         {
                           return c.get() == rawPtr;
                         });

  if (it != hand.end())
  {
    auto extracted = *it;
    hand.erase(it);
    return extracted;
  }
  return nullptr;
}
