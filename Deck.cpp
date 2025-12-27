// --------------------------- Deck.cpp ---------------------------
//
// Diese Datei implementiert die Klasse Deck, die Karten aus einer
// vorgegebenen Reihenfolge lädt, speichert und zieht, wobei eine
// CardFactory zur Instanziierung verwendet wird.
//
// Gruppe: 051
//
// Autor: Miloš Đukarić, Florian Kerman, Stefan Jović
// ------------------------------------------------------------------------
#include "Deck.hpp"
#include "CardFactory.hpp"
#include <memory>

using namespace std; // zur besseren Lesbarkeit Symbole aus std übernehmen

// --------------------------------------------------------------------------
// Lädt eine Sequenz von Karten-IDs in das Deck, mithilfe der CardFactory.
// Vorherige Karten werden gelöscht, gültige Karten hinzugefügt.
// Der Ziehzeiger wird zurückgesetzt.
//
// @param cardIDs Vektor von Karten-IDs
// @param factory CardFactory zum Erstellen der Karten
// --------------------------------------------------------------------------
void Deck::loadFromIDs(const vector<string> &cardIDs, CardFactory &factory)
{
  cards.clear(); // vorherige Inhalte entfernen
  for (const auto &id: cardIDs)
  {
    auto card = factory.createCardByID(id);
    if (card)
    {
      cards.push_back(card);
    }
    // wenn die Factory nullptr zurückgibt, ungültige ID überspringen
  }
  currentIndex = 0; // Ziehzeiger auf den Anfang des Decks zurücksetzen
}

// --------------------------------------------------------------------------
// Zieht die nächste Karte aus dem Deck, wenn verfügbar.
//
// @return shared_ptr zur gezogenen Karte oder nullptr, wenn Deck leer ist
// --------------------------------------------------------------------------
shared_ptr<Card> Deck::draw()
{
  if (isEmpty())
  {
    return nullptr;
  }
  return cards[currentIndex++];
}

// --------------------------------------------------------------------------
// Prüft, ob das Deck leer ist (keine Karten mehr zum Ziehen).
//
// @return true wenn leer, sonst false
// --------------------------------------------------------------------------
bool Deck::isEmpty() const
{
  return currentIndex >= cards.size();
}

// --------------------------------------------------------------------------
// Gibt zurück, wie viele Karten noch im Deck sind.
//
// @return Anzahl der verbleibenden Karten
// --------------------------------------------------------------------------
size_t Deck::remaining() const
{
  return cards.size() - currentIndex;
}

// --------------------------------------------------------------------------
// Bietet schreibgeschützten Zugriff auf die gesamte Kartenliste.
//
// @return konstante Referenz auf den Vektor von Kartenzeigern
// --------------------------------------------------------------------------
const vector<shared_ptr<Card> > &Deck::getCards() const
{
  return cards;
}
