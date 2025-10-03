Am inceput prin a crea un DIE care sa mi verifice daca deschiderile de fisiere/
alocarile de memorie au fost ok sau nu (ca sa nu trebuiasca sa verific manual
la fiecare fisier/alocare). 

La inceput programul deschide fisierul tema1.in de unde se citesc datele
si fisierul tema1.out unde se vor afisa lucrurile cerute. Apoi se citeste 
numarul de pagini si acestea, iar la final pe pozitia 0 in vectorul de pagini
se pune pagina implicita (care se mentioneaza in cerinta ca nu se citeste dar
care poate fi necesara in diferite operatii precum page), dupa care se
initializeaza browserul cu tabul initial si pagina implicita. Dupa aceea se
citeste numarul de comenzi si acestea.

-pt NEW_TAB: se apeleaza functia new_tab, care creeaza un nou tab pe pozitia
cnt (care reprezinta valoarea tabului ce va putea fi deschis urmatorul, ne 
trebuie in caz ca se inchid alte taburi sa retinem ce id ar avea urmatorul tab)
caruia ii deschide pagina implicita si initializeaza stivele prin functia
implicit_page, pe care apoi il adauga in lista de taburi a browserului.

-pt CLOSE: se apeleaza functia close, care daca se incearca inchiderea tabului
cu id 0 va afisa eroare, iar in caz contrar se elimina din lista tabul curent,
eliberandu-se memoria sa si a stivelor sale, iar tabul curent devine tabul 
din stanga celui inchis

-pt OPEN: se verifica daca exista tabul cu id ul cerut: daca da, e deschis
(tabul curent al browserului devine acest tab), daca nu se afiseaza eroarea

-pt NEXT: se intra in functia next. Daca size ul listei de taburi este 1 
inseamna ca e doar tabul santinela deci ramane tot el, altfel se deschide
urmatorul tab (avand grija ca in cazul in care tabul curent este ultimul sa
se sara nodul santinela care ar fi teoretic urmatorul in lista)

-pt PREV: se intra in functia prev care imi face tabul curent sa fie cel
precedent (de asemenea avand grija sa se sara nodul santinela)

Pentru urmatoarele operatii (folosind stivele backward si forward) am implementat
functii de push_page (care are la baza functia add_page, adaugand noua pagina
la inceputul listei aferente stivei), pop_page (bazata pe remove_page, care 
sterge pagina de la inceputul listei stivei), st_peek (care afiseaza elementul
din varful stivei), st_clear (care goleste stiva folosind functia ll_free), 
st_create (care creeaza stiva, alocand memoria necesara), st_get_size si
st_is_empty.

-pt PAGE: functia page verifica existenta paginii cu id ul cerut: daca nu
exista se afiseaza eroare, altfel se pune pagina curenta in stackul backward,
pagina curenta devine pagina gasita, iar stiva forward se goleste cu functia
st_clear

-pt BACKWARD: se apeleaza functia backward, care imi afiseaza mesajul de eroare
daca e goala stiva backward, altfel imi pune pagina curenta in stiva forward,
pagina din varful stivei backward devine pagina curenta, iar apoi i se da pop
din stackul backward

-pt FORWARD: se apeleaza functia forward, care imi afiseaza mesajul de eroare
daca e goala stiva, altfel imi pune pagina curenta in stiva backward, pagina
din varful stivei backward devine pagina curenta, iar apoi i se da pop din
foward

-pt PRINT: se afiseaza id ul tabului curent, dupa care se merge in dreapta
in lista circulara pana se ajunge inapoi la acesta, afisand pt fiecare tab
id ul sau. La final se afiseaza descrierea tabului curent

-pt PRINT_HISTORY: daca nu exista tabul cu id ul cerut se afiseaza eroarea,
altfel se afiseaza mai intai url urile din stackul foward invers (deci de la
ultimul tab spre varf), apoi url ul paginii curente, iar apoi cele din stiva
backward in mod normal (de la varf spre ultimul)

Apoi in main se elibereaza memoria ocupata de descrierile paginilor si apoi
toata memoria browserului cu functia free_browser, toate taburile si stivele
lor, iar la final nodul santinela si intregul browser. 
