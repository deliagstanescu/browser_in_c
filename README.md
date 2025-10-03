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

Outputul checkerului local:
-= TEMA 1 SDA =-

README: 5/5
01.When_NoPagesProviedAndPrintIsTheOnlyOperation_Should_PrintTab0.in: 5/5
  Valgrind PASSED
02.When_NoPagesProviedAnd3TabsOpen_Should_PrintTabs.in: 5/5
  Valgrind PASSED
03.When_NoPagesProviedAnd3TabsOpenAnd2TabsClosed_Should_PrintTabs.in: 2/2
  Valgrind PASSED
04.When_NoPagesProviedAnd1TabsOpenAnd2TabsClosed_Should_ReturnOnlyError.in: 2/2
  Valgrind PASSED
05.When_NoPagesProviedAnd1TabsOpenAnd2TabsClosedAndPrint_Should_ReturnErrorAndPrintDefaultTab.in: 3/3
  Valgrind PASSED
06.When_NoPagesProviedAnd2TabsOpenAnd1TabsClosedAndPrintAnd1TabsOpenAndPrint_Should_PrintMultipleTimes.in: 3/3
  Valgrind PASSED
07.When_NoPagesProviedAnd2TabsOpenAndOpenAndPrint_Should_PrintInTheCorrectOrder.in: 2/2
  Valgrind PASSED
08.When_NoPagesProvieAndOpenTabThatDoesNotExists_Should_ReturnError.in: 3/3
  Valgrind PASSED
09.When_NoPagesProvieAndMultipleNewTabsAndOpenAndPrint_Should_PrintCorrectOrder.in: 3/3
  Valgrind PASSED
10.When_NoTabsAndNextAndPrint_Should_PrintTabs.in: 3/3
  Valgrind PASSED
11.When_NoTabsAndPrevAndPrint_Should_PrintTabs.in: 3/3
  Valgrind PASSED
12.When_NewTabsAndNextAndPrint_Should_PrintTabs.in: 3/3
  Valgrind PASSED
13.When_NewTabsAndPrevAndPrint_Should_PrintTabs.in: 3/3
  Valgrind PASSED
14.When_NewTabsAndPrevsAndNextsAndPrint_Should_PrintTabs.in: 2/2
  Valgrind PASSED
15.When_NewTabsAndClosesAndPrevsAndNextsAndPrint_Should_PrintTabs.in: 2/2
  Valgrind PASSED
16.When_NewTabsAndClosesAndOpensAndPrevsAndNextsAndPrint_Should_PrintTabs.in: 2/2
  Valgrind PASSED
17.When_PagesAndNewTabsAndClosesAndOpensAndPrevsAndNextsAndPrints_Should_PrintTabs.in: 3/3
  Valgrind PASSED
18.When_NoPagesProviedAndPage_Should_ReturnError.in: 2/2
  Valgrind PASSED
19.When_PagesAndPageThatDoesNotExists_Should_ReturnError.in: 2/2
  Valgrind PASSED
20.When_PagesAndPageAndPrint_Should_PrintCurrentPage.in: 2/2
  Valgrind PASSED
21.When_PagesAnd2NewTabsAndPageAndPrintAndPageAndPrint_Should_PrintMultipleTimes.in: 3/3
  Valgrind PASSED
22.PrintHistory_NoPages_Basic.in: 2/2
  Valgrind PASSED
23.PrintHistory_NoPages_Basic_Error.in: 2/2
  Valgrind PASSED
24.PrintHistory_Pages_Basic.in: 3/3
  Valgrind PASSED
25.Backward_NoPages_Basic_Error.in: 2/2
  Valgrind PASSED
26.Backward_Pages_Basic.in: 2/2
  Valgrind PASSED
27.Backward_Pages_Basic_Error.in: 3/3
  Valgrind PASSED
28.Forward_NoPages_Basic_Error.in: 2/2
  Valgrind PASSED
29.Forward_Pages_Basic.in: 2/2
  Valgrind PASSED
30.Forward_Pages_Basic_Error.in: 3/3
  Valgrind PASSED
31.ComplexTest.in: 2/2
  Valgrind PASSED
32.ComplexTest.in: 2/2
  Valgrind PASSED
33.ComplexTest.in: 2/2
  Valgrind PASSED
34.ComplexTest.in: 2/2
  Valgrind PASSED
35.ComplexTest.in: 2/2
  Valgrind PASSED
36.ComplexTest.in: 2/2
  Valgrind PASSED
37.ComplexTest.in: 2/2
  Valgrind PASSED
38.ComplexTest.in: 2/2
  Valgrind PASSED

Total: 100/100
Valgrind: 20/20
