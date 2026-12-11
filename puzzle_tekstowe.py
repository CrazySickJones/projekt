import random

class Plansza:
    def __init__(self, wielkosc = 4):
        self.wielkosc = wielkosc
        self.kafelki = list(range(1, wielkosc * wielkosc)) + [0] # 0 odpowiada pustemu polu
    def czy_ulozona(self):
        wzorzec = list(range(1, self.wielkosc * self.wielkosc)) + [0] # Sprawdzamy, czy kafelki są ułożone w kolejności wzorca jeśli tak, otrzymujemy True jeśli nie False
        return self.kafelki == wzorzec
    def pokaz(self):
        for r in range(self.wielkosc): # w tej pętli przekształcamy listę kafelków w wiersze i kolumny, Zorianko moja
            poczatek = r * self.wielkosc
            koniec = poczatek + self.wielkosc
            wiersz = self.kafelki[poczatek:koniec]
            teksty = []
            for liczba in wiersz: # a tutaj wyrównujemy tekst kafelków żeby nie był rozlazły i się ładnie wszystko prezentowało misiaczku
                if liczba == 0:
                    teksty.append(" .")
                else:
                    teksty.append(f"{liczba:>2}")
            print("  ".join(teksty))
    def znajdz_puste(self): #Tutaj szukamy 0 na którym polu występuje okokok
        pozycja = self.kafelki.index(0)
        wiersz = pozycja // self.wielkosc
        kolumna = pozycja % self.wielkosc
        return wiersz, kolumna
    def czy_sasiaduje(self, numer): # A tutaj mamy funkcję sprawdzającą czy kafelek sąsiaduje z pustym polem jak tak to bedziemy miec true lub false zalezy czy sasiaduje
        pozycja = (self.kafelki.index(numer))
        w1 = pozycja // self.wielkosc
        k1 = pozycja % self.wielkosc
        w2, k2 = self.znajdz_puste()
        return abs(w1 - w2) + abs(k1 - k2) == 1
    def przesun(self, numer): # Tutaj mamy funkcję przesuwającą kafelek jeśli sąsiaduje z pustym polem
        if not self.czy_sasiaduje(numer):
            return False
        pozycja_kafelka = self.kafelki.index(numer)
        pozycja_pustego = self.kafelki.index(0)
        self.kafelki[pozycja_kafelka], self.kafelki[pozycja_pustego] = self.kafelki[pozycja_pustego], self.kafelki[pozycja_kafelka]
        return True
    def wymieszaj(self, ruchy = 200):
        for _ in range(ruchy):
            mozliwe = []
            for numer in self.kafelki:
                if numer != 0 and self.czy_sasiaduje(numer):
                    mozliwe.append(numer)
            wybrany = random.choice(mozliwe)
            self.przesun(wybrany)

plansza = Plansza()
#print(plansza.czy_ulozona())

#plansza.kafelki = [1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,0]
#print(plansza.czy_ulozona())
    
#plansza.pokaz()

#w, k = plansza.znajdz_puste()
#print(w, k)

#print(plansza.czy_sasiaduje(1))

#print(plansza.przesun(11))
#print(plansza.przesun(15))
plansza.wymieszaj(5)
#plansza.pokaz()
#print(plansza.czy_ulozona())
ruchy = 0
while not plansza.czy_ulozona(): # nasza DOSŁOWNIE GRA TAK GRA JEST W TEJ PETLI ZIOM
    plansza.pokaz()
    tekst = input("Który kafelek przesunąć?")
    try:
        numer = int(tekst)
    except ValueError: # tu po prostu robimy żeby nie wyskakiwał błąd jak ktoś wpisze coś innego niż liczba
        print("Wpisz liczbę! ")
        continue
    if plansza.przesun(numer):
        ruchy += 1
    else:
        print("Tego się nie da broski")
print("Wygrana w ", ruchy, "ruchach!")

