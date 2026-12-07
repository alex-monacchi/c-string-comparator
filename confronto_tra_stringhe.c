/**************************************************************/
/*    Progetto per la sessione d'esame invernale 2024/2025    */
/*         Insegnamento di Programmazione Procedurale         */
/*                                                            */
/*         Programma per confrontare due stringhe             */
/*                                                            */
/*   Autori: Monacchi Alex           Matricola: 327688        */
/*           Caiazzo Maria                      333934        */
/**************************************************************/

/*****************************/
/* inclusione delle librerie */
/*****************************/

#include <stdio.h> 
#include <stdlib.h> 
#include <string.h> 
#include <ctype.h>

/********************************/
/* dichiarazione delle funzioni */
/********************************/

char* acquisisci_stringa       (const char*);
int verifica_stringa           (const char*); 
char* alloca_copia_stringa     (const char*); 
int confronta_stringhe         (const char*,
	                        const char*);
void esito_confronto           (int); 
int confronta_prefisso         (const char*,
	                        const char*);
void esito_confronto_prefisso  (int,
	                        int);
void stampa_caratteri_giganti  (const char*);

/******************************/
/* definizione delle funzioni */
/******************************/

/* definizione della funzione main */
int main(void) 
{ 
  /* dichiarazione delle variabili locali della funzione */
  char* stringa1 = NULL;   /* input: prima stringa */
  char* stringa2 = NULL;   /* input: seconda stringa */

  /* acquisizione e validazione della prima stringa */
  do
  {
    stringa1 = acquisisci_stringa("prima");
  }
  while (!verifica_stringa(stringa1));
  
  /* acquisizione e validazione della seconda stringa */
  do 
  {
    stringa2 = acquisisci_stringa("seconda");
  } 
  while (!verifica_stringa(stringa2));
  
  /* confrontare le stringhe */
  int risultato_confronto = confronta_stringhe(stringa1,
		                               stringa2);
  esito_confronto(risultato_confronto);
  printf("\n");

  /* confrontare i prefissi */
  esito_confronto_prefisso(confronta_prefisso(stringa1,
			                      stringa2),
                           confronta_prefisso(stringa2,
				              stringa1));

  /* liberare la memoria allocata dinamicamente */
  free(stringa1);
  free(stringa2);
  return 0;
}

/* definizione della funzione per acquisire una stringa */
char* acquisisci_stringa(const char *messaggio) /* input: testo da visualizzare */
{
  /* dichiarazione delle variabili locali della funzione */
  char *stringa = NULL;  /* output: puntatore alla stringa acquisita */
  int lunghezza = 0;     /* lavoro: indice per i caratteri inseriti */
  char carattere;        /* lavoro: carattere corrente in lettura */
  int errore = 0;        /* lavoro: variabile per indicare errori di allocazione */

  /* stampare il messaggio di richiesta input*/
  printf("Digitare la %s stringa (solo lettere minuscole): ",
	 messaggio);

  /* leggere la stringa carattere per carattere */
  while ((carattere = getchar()) != '\n' && carattere != EOF) 
  {
    /* riallocare dinamicamente la memoria */
    char *temp = realloc(stringa,
		         (lunghezza + 1) * sizeof(char));
    if (temp == NULL) 
    {
      printf("Errore di allocazione della memoria.\n");
      errore = 1;
    } 
    else 
    {
      /* memorizzare il carattere e avanzare l'indice */
      stringa = temp;
      stringa[lunghezza] = carattere;
      lunghezza++;
    }
  }
  
  /* inserire il terminatore */
  if (!errore) 
  {
    char *temp = realloc(stringa,
		         (lunghezza + 1) * sizeof(char));
    if (temp == NULL) 
    {
      printf("Errore di allocazione della memoria.\n");
      errore = 1;
    }
    else
    {
      stringa = temp;
      stringa[lunghezza] = '\0';
    }
  }

  /* liberare la memoria in caso di errore */
  if (errore) 
  {
    free(stringa);
    stringa = NULL;
  }
  return stringa;
}

/* definizione della funzione per verificare se una stringa è valida */
int verifica_stringa(const char *str) /* input: stringa da verificare */
{
  /* dichiarazione delle variabili locali della funzione */
  int valida = 1; /* output: esito della verifica */
  int i = 0;      /* lavoro: indice per iterare i caratteri della stringa */
  int lunghezza;  /* lavoro: numero di caratteri nella stringa */

  /* verificare che la stringa non sia vuota  */
  if (str == NULL || str[0] == '\0' || str[0] == '\n') 
  {
    printf("Errore: la stringa non può essere vuota.\n");
    valida = 0;
  } 
  else 
  {
    lunghezza = strlen(str);
    /* verificare che la stringa non contenga spazi */
    if (isspace((unsigned char)str[0]) || isspace((unsigned char)str[lunghezza - 1])) 
    {
      printf("Errore: inserire solo lettere minuscole e senza spazi.\n");
      valida = 0;
    } 
    else 
    {
      /* verificare che la stringa contenga solo caratteri validi */
      while (i < lunghezza && valida) 
      {
        if (!islower((unsigned char)str[i])) 
        {
          printf("Errore: inserire solo lettere minuscole e senza spazi.\n");
          valida = 0;
        }
        i++;
      }
    }
  }
 return valida;
}

/* definizione della funzione per allocare e copiare una stringa */
char* alloca_copia_stringa(const char* originale) /* input: stringa da copiare */
{
  /* dichiarazione delle variabili locali della funzione */
  size_t lunghezza; /* lavoro: lunghezza della stringa */
  char* copia;      /* output: stringa allocata e copiata */

  /* calcolare la lunghezza della stringa originale */
  lunghezza = strlen(originale);
    
  /* allocare la memoria per la copia della stringa */
  copia = (char*)malloc((lunghezza + 1) * sizeof(char));
    
  /* verificare l'esito dell'allocazione */
  if (copia != NULL)
  {
    /* copiare il contenuto della stringa originale */
    strcpy(copia, 
	   originale);
  }
  else
  {
    fprintf(stderr,
	    "Errore: allocazione della memoria fallita.\n");
  }      
  return copia;
}

/* definizione della funzione per confrontare due stringhe */
int confronta_stringhe(const char *str1,  /* input: prima stringa */
                       const char *str2)  /* input: seconda stringa */
  
{
  /* dichiarazione delle variabili locali della funzione */
  int i = 0;          /* lavoro: indice per confrontare i caratteri delle stringhe */
  int risultato = 0;  /* output: esito del confronto tra le stringhe */

  /* confrontare i caratteri fino alla fine di una delle stringhe */
  while (str1[i] != '\0' && str2[i] != '\0') 
  { 
    if (risultato == 0)
    {  
      if (str1[i] > str2[i]) 
      {        
        risultato = 1; /* la prima stringa è maggiore */     
      }
      else if (str1[i] < str2[i]) 
      {
        risultato = -1; /* la seconda stringa è maggiore */      
      }
    } 
    i++; /* incremento della variabile di scorrimento */
  }
  
  /* verificare quale stringa termina prima */
  if (risultato == 0)
  { 
    if (str1[i] == '\0' && str2[i] != '\0') 
    { 
      risultato = -1; /* la seconda stringa è maggiore */
    }  
    else if (str1[i] != '\0' && str2[i] == '\0') 
    {
      risultato = 1;  /* la prima stringa è maggiore */
    }
  }  
  return risultato; 
}

/* definizione della funzione per stampare l'esito del confronto */
void esito_confronto(int risultato) /* input: esito del confronto tra le stringhe */
{
  printf("Risultato del confronto tra le stringhe:\n\n");	
  /* caso: le stringhe sono uguali */
  if (risultato == 0) 
  {
    stampa_caratteri_giganti("0");
  }
  /* caso: la prima stringa è maggiore della seconda */
  else if (risultato > 0) 
  {
    stampa_caratteri_giganti("1");
  }
  /* caso: la prima stringa è minore della seconda */
  else 
  {
    stampa_caratteri_giganti("-1");
  }
}

/* definizione della funzione per verificare se una stringa è prefisso di un'altra */
int confronta_prefisso(const char *stringa1, /* input: prima stringa */
	               const char *stringa2) /* input: seconda stringa */

{
  /* dichiarazione delle variabili locali della funzione */
  int risultato;  /* output: esito del confronto tra le stringhe */

  /* verificare se stringa1 è terminata */
  if (*stringa1 == '\0') 
  {
    risultato = 1; /* stringa1 è prefisso di stringa2 */
  }
  /* verificare se stringa2 è terminata o i caratteri non corrispondono */
  else if (*stringa2 == '\0' || *stringa1 != *stringa2) 
  {
    risultato = 0; /* prefisso non corrisponde */
  }
  else
  {
    /* chiamata ricorsiva per confrontare i caratteri successivi */
    risultato = confronta_prefisso(stringa1 + 1,
		                   stringa2 + 1); 
  }
  return risultato; 
}

/* definizione della funzione per stampare l'esito del confronto prefisso */
void esito_confronto_prefisso(int esito_prefisso1, /* input: esito del primo confronto */
	                      int esito_prefisso2) /* input: esito del secondo confronto */

{ 
  /* caso: entrambi i prefissi sono validi */
  if (esito_prefisso1 && esito_prefisso2) 
  {
    stampa_caratteri_giganti("1 compare inizio 2");
    printf("\n"); /* stampa una nuova riga */
    stampa_caratteri_giganti("2 compare inizio 1");
  }
  /* caso: solo il primo prefisso è valido */
  else if (esito_prefisso1) 
  {
    stampa_caratteri_giganti("1 compare inizio 2");
    printf("\n"); 
    stampa_caratteri_giganti("2 non compare inizio 1");
  }
  /* caso: solo il secondo prefisso è valido */
  else if (esito_prefisso2) 
  {
    stampa_caratteri_giganti("2 compare inizio 1");
    printf("\n"); 
    stampa_caratteri_giganti("1 non compare inizio 2");
  }
  /* caso: nessuno dei due prefissi è valido */
  else 
  {
    stampa_caratteri_giganti("1 non compare inizio 2");
    printf("\n"); 
    stampa_caratteri_giganti("2 non compare inizio 1");
  }
}

/* definizione della funzione per stampare un messaggio in caratteri giganti */
void stampa_caratteri_giganti(const char *messaggio) /* input: messaggio da stampare */
{ 
  /* dichiarazione delle variabili locali della funzione */
  int riga;  /* lavoro: indice per la riga corrente della rappresentazione */
  int i;     /* lavoro: indice per il carattere corrente della riga */

  /* tabella statica contenente la rappresentazione gigante dei caratteri */
  static const char* CARATTERE[128][5] = {

  ['0'] = { "*****", /* carattere '0' */
            "*   *",
            "*   *",
            "*   *",
            "*****" },

  ['1'] = { "  *  ", /* carattere '1' */
            " **  ",
            "* *  ",
            "  *  ",
            "*****" },

  ['-'] = { "     ", /* carattere '-' */	     
            "     ",
            "*****",
            "     ", 
            "     " },

  ['2'] = { "*****", /* carattere '2' */
            "    *",
            "*****",
            "*    ",
            "*****" },

  ['a'] = { "  *  ", /* carattere 'a' */
            " * * ",
            "*****",
            "*   *",
            "*   *" },

  ['c'] = { "*****", /* carattere 'c' */
            "*    ",
            "*    ",
            "*    ",
            "*****" },

  ['e'] = { "*****", /* carattere 'e' */
            "*    ",
            "*****",
            "*    ",
            "*****" },

  ['i'] = { "*****", /* carattere 'i' */
            "  *  ",
            "  *  ",
            "  *  ",
            "*****" },

  ['n'] = { "*   *", /* carattere 'n' */
            "**  *",
            "* * *",
            "*  **",
            "*   *" },

  ['o'] = { "*****", /* carattere 'o' */
            "*   *",
            "*   *",
            "*   *",
            "*****" },

  ['r'] = { "*****", /* carattere 'r' */
            "*   *",
            "*****",
            "*  * ",
            "*   *" },

  ['p'] = { "*****", /* carattere 'p' */
            "*   *",
            "*****",
            "*    ",
            "*    " },

  ['m'] = { "*   *", /* carattere 'm' */
            "** **",
            "* * *",
            "*   *",
            "*   *" },

  ['z'] = { "*****", /* carattere 'z' */
	    "   * ",
	    "  *  ",
	    " *   ",
	    "*****" }  
  };
   
  /* ciclo su ciascuna delle 5 righe della rappresentazione del carattere */
  for (riga = 0; 
       riga < 5;
       riga++) 
  {
    /* iterazione su ogni carattere del messaggio */
    for (i = 0;
         messaggio[i] != '\0';
         i++) 
    {
      char c = messaggio[i]; /* carattere corrente */
            
      /* controllare se il carattere corrente è presente nella tabella */
      if (CARATTERE[(int)c][riga] != NULL) 
      {
        /* stampare la riga corrente del carattere */
        printf("%s ",
	       CARATTERE[(int)c][riga]);
      } 
      else 
      {
        /* stampare uno spazio (carattere non definito) */
        printf("  ");
      }
    }
      /* fine della riga corrente, stampa di un a capo */
      printf("\n");
  }
}
	         


