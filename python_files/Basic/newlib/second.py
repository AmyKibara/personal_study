


import random
class Deck:
    def __init__(self):
        suits = ["spades", "clubs", "hearts", "diamonds"]
        rank_value=[
            {"rank":"K", "value":10},
            {"rank":"Q", "value":10},
            {"rank":"J", "value":10},
            {"rank":"10", "value":10},
            {"rank":"9", "value":9},
            {"rank":"8", "value":8},
            {"rank":"7", "value":7},
            {"rank":"6", "value":6},
            {"rank":"5", "value":5},
            {"rank":"4", "value":4},
            {"rank":"3", "value":3},
            {"rank":"2", "value":2},
            {"rank":"A", "value":11}
        ]
        self.all_cards = []
        for x in suits:
            for y in rank_value:
                self.all_cards.append(Card(x, y))
    def shuffle(self):
        """Shuffles the deck of cards."""
        if len(self.all_cards) > 1:
            random.shuffle(self.all_cards)
    def deal(self, num):
        """Deals a specified number of cards from the top of the deck."""
        dealt_cards = []
        if num == 0:
            print("Empty Deck")
            return []
        for _ in range(min(num, len(self.all_cards))):#prints minimum
            drawn = self.all_cards.pop()
            dealt_cards.append(drawn) 
        return dealt_cards

class Card: #card objects created in deck class, with suit and rank dict, card class for showing cards solely when printed
    def __init__(self, x, y):
        self.suit = x
        self.rank = y["rank"]
        self.card_value = y["value"]
    def __str__(self):
        return (f"{self.rank} of {self.suit}")
    def __repr__(self):
       return self.__str__()

class Hand: # Hand class to hold cards and calculate value, created for the player and dealer, then dealer set to true
    def __init__(self, dealer = False):
        self.cards = [] # List of Card objects from card class, with suit and rank dict
        self.dealer = dealer
        self.value = 0
    def addcards(self, cards_list): #cardlist from deal(1)
        """Adds a list of cards to the hand."""
        self.cards.extend(cards_list)
    def calculate_value(self):
        """Calculates the total value of the hand, accounting for aces, only, to be called in getvalue."""
        self.value = 0
        has_ace = False
        for x in self.cards:#operates on card objects, with suit rank and card_value attributes
            if x.rank == "A":
                has_ace = True
            self.value += x.card_value
        if has_ace and self.value >21:
            self.value -= 10
    def getvalue(self):
        """Returns the current value of the hand."""
        self.calculate_value()
        return self.value
    def blackjack(self):
        return self.getvalue() == 21  #returns True if value is 21, else False
    def display(self,show_dealer = False): #showdealer i think hides card until when we want to reveal it, upon when we'll make it true and then the if will be skipped because showdealer will be false
        print(f"{'Dealer' if self.dealer else 'Player'} Hand:")
        for i,x in enumerate(self.cards):
            if i == 0 and self.dealer and not show_dealer and not self.blackjack(): #man i'm not even sure anymore just trues n falses here, for dealer all are true but for player self.dealer isnt true
                print("🛞")
            else:
                print(x)
        if not self.dealer: # If not dealer, show value, so for player prints both cards and value, but dealer only prints not first card
            print(f"Value: {self.getvalue()}")
        if self.dealer and show_dealer: #if dealer and show_dealer is true, then print value
            print(f"Value: {self.getvalue()}")

class Game:
    def play(self):
        game_number = 0
        games_to_play = 0
        while games_to_play<= 0:
            try:
                games_to_play = int(input("How many games do you want to play? "))
                if games_to_play > 0:
                    break
            except ValueError:
                print("Please enter a valid number.")
            except Exception as e: #any other random err
                print(f"Some random error occurred: {e}")
        while game_number < games_to_play:
            game_number += 1
            print(f"\nStarting game {game_number} of {games_to_play}")
            #creating deck object, shuffling it, creating player and dealer hand objects, dealing cards and displaying them
            deck_one = Deck()
            deck_one.shuffle()
            player =  Hand()
            dealer =  Hand(dealer=True) 
            for _ in range(2):
                player.addcards(deck_one.deal(1))
                dealer.addcards(deck_one.deal(1))
            player.display()
            dealer.display()

            player_value = player.getvalue()
            dealer_value = dealer.getvalue() 
            if player_value>= 21 or dealer_value >= 21: 
                self.winner(player, dealer, game_over=True)
                dealer.display(show_dealer=True)
                continue
            #creating var choice, hit or stand, if hit, deal and display player cards
            choice = ""
            while player.getvalue() <21 and choice not in ["stand", "s"]:
                choice = input("Hit (h) or Stand (s)? ").lower()
                while choice not in ["hit", "h", "stand", "s"]:
                    choice = input("Please enter 'Hit' (h) or 'Stand' (s): ").lower()
                if choice in ["hit", "h"]:
                    player.addcards(deck_one.deal(1))
                    player.display()
                    
            if choice in ["stand", "s"]:
                player.display()
            
            #these two for printing mostly
            if player_value>= 21:
                self.winner(player, dealer, game_over=True)
                dealer.display(show_dealer=True)
                continue
            #dealer's turn
            while dealer_value < 17:
                dealer.addcards(deck_one.deal(1))
                dealer_value = dealer.getvalue()
            dealer.display(show_dealer=True)#game's over now i guess, so show dealer's cards
            # Check for a winner one last time after the dealer's turn
            
            if self.winner(player, dealer):
                print(f"Final Player Value: {player_value}")
                print(f"Final Dealer Value: {dealer_value}")
                self.winner(player, dealer, game_over=True) 
                continue
            else:
                player_value = player.getvalue()
                dealer_value = dealer.getvalue()
                print("\nFinal Results:")
                print(f"Player Hand: {player_value}")
                print(f"Dealer Hand: {dealer_value}")
                self.winner(player, dealer, game_over=True)
        print("Nice🙂")

    def winner(self, player_hand, dealer_hand,game_over=False):
        """Determines the winner of the game."""
        player_value = player_hand.getvalue()
        dealer_value = dealer_hand.getvalue()
        if not game_over:
            if player_value > 21:
                print("Player busts! Dealer wins!")
                return True
            elif dealer_value > 21:
                print("Dealer busts! Player wins!")
                return True
            elif player_hand.blackjack() and not dealer_hand.blackjack():
                print("Player has Blackjack! Player wins!")
                return True
            elif dealer_hand.blackjack() and not player_hand.blackjack():
                print("Dealer has Blackjack! Dealer wins!")
                return True
        else:
            if player_value > dealer_value:
                print("Player wins!")
            elif dealer_value > player_value:
                print("Dealer wins!")
            else:
                print("It's a tie!")
            return True
        return False # so that the game continues if no winner yet(self.winner is false)


First_Game = Game()
First_Game.play()