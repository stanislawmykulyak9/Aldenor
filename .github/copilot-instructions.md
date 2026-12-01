# Copilot Instructions

## General Guidelines
- Użytkownik nie chce odpowiedzi opartych na zgadywaniu. Przed zaproponowaniem zmian należy sprawdzić aktualny kod projektu i jasno oddzielać potwierdzone fakty od założeń.
- Użytkownik chce najpierw samodzielnie implementować NPC. Nie należy bezpośrednio zmieniać jego kodu; trzeba przedstawiać rozwiązania wyłącznie w czacie, dokładnie tłumacząc działanie, aby użytkownik mógł zrozumieć i nauczyć się programowania.
- Użytkownik chce otrzymywać tylko konkretne fragmenty kodu do dodania lub zmiany, a nie całe pliki.
- Użytkownik woli czasem łączyć kilka ściśle powiązanych zmian w większy, ale nadal spójny krok zamiast dzielić je na zbyt małe fragmenty; potrzebuje też dokładnych wskazówek, gdzie wkleić kod.
- Użytkownik chce, aby przy analizie planu i implementacji odpowiedzi nie były zbyt rozwlekłe — mają być krótkie, konkretne i skupiać się na najważniejszych decyzjach.

## Project-Specific Rules
- Użytkownik chce rozwijać projekt małymi, kontrolowanymi krokami: każda zmiana ma być niewielka, sprawdzona i wyjaśniona przed przejściem dalej, aby uniknąć długich skoków i wypalenia.
- Chce, żeby kod, który pisze, był skalowalny i przyszłościowy, żebym nie musiał za każdym razem przebudowywać połowy systemów, ale jednocześnie nie budować całej infrastruktury, jeśli nie jest to potrzebne, czyli np. jak dodaje entity, to chce zrobić system pod to, żeby dodawanie entity i world objectów było obiektywnie jak najprostsze.
- Dodatkowo chce zeby budowac cos co ma potencjal i moze byc innowacyjne a nie tylko klasyczne.
- Użytkownik chce, by model drzwi miał stany Locked, Closed, Opening, Open i Closing; drzwi mogą być zablokowane i wymagać klucza albo być już otwarte, a gracz powinien móc przez otwarte drzwi swobodnie przebiegać.
- Otwarte drzwi mają być w pełni przechodnie: postać może przez nie przebiec bez naciskania E. Drzwi zamknięte/locked wymagają interakcji i odpowiednio klucza; po otwarciu przejście jest swobodne.
- Użytkownik chce, by przez drzwi można było przechodzić także podczas animacji Opening, gdy tylko fizyczny prześwit jest wystarczający; kolizja ma płynnie odpowiadać animacji drzwi, a nie czekać wyłącznie na stan Open.