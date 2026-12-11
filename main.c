#include <stdio.h>
#include <string.h>
#include<ctype.h>
#include <time.h>
#include <unistd.h>
#define n 70 //n : c’est la taille du tableau, c’est-à-dire le nombre maximum de questions que le tableau peut contenir
#define taille 200 //taille:c est la taille ou bien la longueur de chaque question
typedef struct
{
    char ques[taille];// j ai crée un enregistrement pour garder les questions a proposer apres
    char op[4][100];//op pour options :c est le nombre des option ou des propositions de réponses pour chaque question et 100est la taille de chaque proposition
    char tb;//tb c est a dire très bien pour les réponses correctes A,B,C,D
}quest;
quest jeu[n];
//variable globale
char name[100];//se trouve dans vois account
int age;//se trouve dans void account +void grand challenge + void record
int score = 0;//se trouve dans void grand_challenge+void show score
int highest_score = 0;      // record du jeu
char best_player[100]; //nom du gagnant du record
//prototype
void interface();
void affichage_menu();
void menu();
void help();
void quit();
void account();
void remplir_quest(quest jeu[]);
void mix();
void premier_manche();
void grand_challenge();
void show_score();
void new_record();
void show_record();

void show_record()
{
    printf("\n======== RECORD =========\n");
    if(highest_score == 0)
    {
        printf("NO RECORD YET. BE THE FIRST TO SET ONE!\n");
    }
    else
    {
        printf("BEST PLAYER : %s\n", best_player);
        printf("HIGHEST PRIZE : %d $\n", highest_score);
    }
    printf("==========================\n\n");
}

void new_record(int final_score)
{
    if(final_score > highest_score)
    {
        highest_score = final_score;
        strcpy(best_player, name);
        printf("\n NEW RECORD !! \n");
        printf("PLAYER : %s\n", best_player);
        printf("HIGHEST PRIZE : %d $\n", highest_score);
    }
}

void mix (int tab[], int lataille)//tab:le tableau des indices des questions+lataille:la taille du tableau des indices
{
    for(int i = lataille - 1; i > 0; i--)//On parcourt le tableau à l’envers(explication dans le rapport)
    {
        int j = rand() % (i + 1);//génère un nombre aléatoire entre 0 et i afin d'échanger un élément avec un autre choisi au hasard
        int tmp = tab[i];//l’élément tab[i] dans une variable temporaire
        tab[i] = tab[j];//l’élément aléatoire tab[j]est mis à la place de tab[i]
        tab[j] = tmp;
    }
}

void premier_manche()
{
    srand(time(NULL));

    int index[30];//index est un tableau remplit par les numeros des questions + 30 c est le nombre des questions qu on va poser dans le 1 er tour

    for(int i = 0; i <30; i++)
        index[i] = i;//remplissage de tableau d index

    mix(index,30);//Les questions sont dans un ordre aléatoire

    int mistake = 0;

    printf("\n\033[33m========== FIRST ROUND ==========\n");
    printf("YOU HAVE TO ANSWER 9 QUESTIONS CORRECTLY TO PASS THE FIRST ROUND \n");
    printf("3 MISTAKES = ELIMINATION\033[0m.\n");
    sleep(3);
    for(int a = 0; a < 12; a++)//les 12 premiers questions sont posees aleatoirement+ a est un compteur
    {
        system("cls");
        int b = index[a];//b donne le numero de la question posée

        printf("\nQuestion %d : %s\n", a+1, jeu[b].ques);//a+1:numero de la question posée
        printf(" %s\n", jeu[b].op[0]);
        printf(" %s\n", jeu[b].op[1]);
        printf(" %s\n", jeu[b].op[2]);
        printf(" %s\n", jeu[b].op[3]);
        char response;
        printf("YOUR RESPONSE : ");
        scanf(" %c", &response);
        sleep(1);
        response = toupper(response);//recuperation de la reponse et on la met en majiscule pour eviter ses obstacles

        if(response == jeu[b].tb)
        {
            printf(" \033[32mCorrect\033[0m !\n");
            sleep(2);
        }
        else
        {
            printf("\033[31m WRONG ! THE RIGHT ANSWER WAS\033[0m %c\n", jeu[b].tb);
            sleep(2);
            mistake++;
        }

        if(mistake >= 3)
        {
            printf("\n\033[31mYOU'VE MADE THREE MISTAKES.\n");
            printf("===== YOU LOST IN THE FIRST ROUND =====\n");
            printf("===== MAYBE YOU SHOULD TRY AGAIN =====\033[0m\n");
            sleep(2);
            system("cls");
            affichage_menu();
            return;
        }
    }
            printf("\n\033[32m AWESOME %s ! YOU PASSED TO THE BIG CHALLENGE ! \n", name);
            printf("===== BIG PRICES ARE WAITING FOR YOU =====\033[0m\n");
            sleep(2);

}

void grand_challenge()
{
    srand(time(NULL));

    int total = 31; // 31 questions : de 31 à 61
    int index[total];

    for(int i = 0, val = 31; i < total; i++, val++)// remplir le tableau avec les numéros 31-> 61
        index[i] = val;
    mix(index, total);// Mélanger les questions
    int montant_max = age * 1000;
    score = 0;

    printf("\n\033[33m===== GRAND CHALLENGE =====\n");
    printf("YOUR AGE: %d YEARS : GOAL : %d $\n", age, montant_max);
    printf("ANSWER CORRECTLY TO WIN !\033[0m\n\n");
sleep(4);
    int i = 0;
    while(score < montant_max && i < total)
    {
        system("cls");
        int q = index[i]; // q=l'indice de la question apres le melange du tableau

        printf("\nQuestion %d : %s\n", i + 1, jeu[q].ques);//i+1 le numero de la quesdtion posée
        printf(" %s\n", jeu[q].op[0]);
        printf(" %s\n", jeu[q].op[1]);
        printf(" %s\n", jeu[q].op[2]);
        printf(" %s\n", jeu[q].op[3]);
        sleep(5);
        char response;
        printf("YOUR ANSWER : ");
        scanf(" %c", &response);
        sleep(3);
        system("cls");
        response = toupper(response);
//tous ce qui précède a les memes explications que dans la procédure de premier manche
        if(response == jeu[q].tb)
        {
            score += 1000;
            if(score > montant_max)
                score = montant_max;

            printf("\033[32mCORRECT ! YOU WON : %d $\033[0m\n", score);
        }
        else
        {
            printf("\n\033[31m WRONG ANSWER!\n");
            printf("YOU LOST EVERYTHING.\033[0m\n");
            affichage_menu();
            return;
        }

        i++;
    }

    printf("\nGREAT! YOU REACHED YOUR GOAL : %d $\n", montant_max);

    char choix;
    printf("\n DO YOU WANT TO:\n");
    printf("1) KEEP YOUR %d $\n", montant_max);
    printf("2) PLAY RISK ROUND FOR A TESLA + $20000\n");
    printf("YOUR CHOICE : ");
    scanf(" %c", &choix);

    if(choix == '1')//l utilisateur a choisit de sauvegarder le montant qui a gangné
    {
        printf("\nYOU CHOSE TO KEEP YOUR %d $ !\n", montant_max);
        new_record(score);

        return;
    }

     tour_du_risque();//l utilisateur a accepter de risquer son montant gané pour une autre round ou il peut gagner une tesla plus que son montont deja gagné
}

void tour_du_risque()
{
    printf("\n===== RISK ROUND =====\n");//j ai pu mixer les indices mais enfin j'ai choisit de les garder ordonnés 62/63/64

    for(int i = 62; i < 65; i++)   // 62, 63, 64
    {
        int q =62;  // q = 62, 63 ou 64

        printf("\nQuestion RISK : %s\n", jeu[q].ques);
        printf("A) %s\n", jeu[q].op[0]);
        printf("B) %s\n", jeu[q].op[1]);
        printf("C) %s\n", jeu[q].op[2]);
        printf("D) %s\n", jeu[q].op[3]);

        char rep;
        scanf(" %c", &rep);
        rep = toupper(rep);

        if(rep != jeu[q].tb)
        {
            printf("\n WRONG YOU LOST EVERYTHING.\n");
            return;
        }
            else{
                q++;
        }
    }

    printf("\n CONGRATULATIONS YOU WON A TESLA + 20000$ !\n");
    score += 20000;
    new_record(score);//new_recod prend la valeur du score car deja risque round est la round la plus avancée et si qqun la passer c est a dire il a atteint la limite

}

void show_score()
{
    printf("\n===== YOUR CURRENT SCORE =====\n");
    printf(" SCORE : %d $\n", score);//le score deja calculer dans grand challenge et risque round
    printf("================================\n\n");
}

void remplir_quest(quest jeu[])
{
strcpy(jeu[0].ques, "Which scientist proposed the theory of classical conditioning?");
strcpy(jeu[0].op[0], " A.Ivan Pavlov");
strcpy(jeu[0].op[1], " B.B.F. Skinner");
strcpy(jeu[0].op[2], " C.Albert Bandura");
strcpy(jeu[0].op[3], " D.John Watson");
jeu[0].tb= 'A';

strcpy(jeu[1].ques, "Who is considered the founder of modern psychology?");
strcpy(jeu[1].op[0], "A.Sigmund Freud");
strcpy(jeu[1].op[1], "B.Wilhelm Wundt");
strcpy(jeu[1].op[2], "C.Jean Piaget");
strcpy(jeu[1].op[3], "D.Carl Jung");
jeu[1].tb='B';

strcpy(jeu[2].ques, "In sociology, what term describes the process by which individuals learn and internalize the values and norms of their culture?");
strcpy(jeu[2].op[0], "A.Assimilation");
strcpy(jeu[2].op[1], "B.Acculturation");
strcpy(jeu[2].op[2], "C.Socialization");
strcpy(jeu[2].op[3], "D.Enculturation");
jeu[2].tb='C';

strcpy(jeu[3].ques, "According to Abraham Maslow, the highest level in the hierarchy of needs is:");
strcpy(jeu[3].op[0], "A.Safety needs");
strcpy(jeu[3].op[1], "B.Esteem needs");
strcpy(jeu[3].op[2], "C.Self-actualization");
strcpy(jeu[3].op[3], "D.Love and belonging");
jeu[3].tb='C';

strcpy(jeu[4].ques, "Which part of the brain is primarily responsible for regulating emotions?");
strcpy(jeu[4].op[0], "A.Cerebellum");
strcpy(jeu[4].op[1], "B.Amygdala");
strcpy(jeu[4].op[2], "C.Hippocampus");
strcpy(jeu[4].op[3], "D.Thalamus");
jeu[4].tb='B';

strcpy(jeu[5].ques, "The study of how humans interact with their environments, including cultural and physical surroundings, is called:");
strcpy(jeu[5].op[0], "A.Anthropology");
strcpy(jeu[5].op[1], "B.Sociology");
strcpy(jeu[5].op[2], "C.Psychology");
strcpy(jeu[5].op[3], "D.Ecology");
jeu[5].tb='D';


strcpy(jeu[6].ques, "Which organ is primarily responsible for detoxifying harmful substances in the human body?");
strcpy(jeu[6].op[0], "A.Kidney");
strcpy(jeu[6].op[1], "B.Liver");
strcpy(jeu[6].op[2], "C.Lung");
strcpy(jeu[6].op[3], "D.Pancreas");
jeu[6].tb='B';

strcpy(jeu[7].ques, "What is the normal resting heart rate for a healthy adult?");
strcpy(jeu[7].op[0], "A.20–40 beats per minute");
strcpy(jeu[7].op[1], "B.40–60 beats per minute");
strcpy(jeu[7].op[2], "C.60–100 beats per minute");
strcpy(jeu[7].op[3], "D.100–140 beats per minute");
jeu[7].tb='C';

strcpy(jeu[8].ques, "Which blood cells are responsible for fighting infections?");
strcpy(jeu[8].op[0], "A.Red blood cells");
strcpy(jeu[8].op[1], "B.Platelets");
strcpy(jeu[8].op[2], "C.White blood cells");
strcpy(jeu[8].op[3], "D.Plasma cells");
jeu[8].tb='C';

strcpy(jeu[9].ques, "What is the main function of insulin in the body?");
strcpy(jeu[9].op[0], "A.Increases blood pressure");
strcpy(jeu[9].op[1], "B.Regulates blood sugar levels");
strcpy(jeu[9].op[2], "C.Aids in protein digestion");
strcpy(jeu[9].op[3], "D.Stimulates red blood cell production");
jeu[9].tb='B';

strcpy(jeu[10].ques, "Which vitamin is essential for blood clotting?");
strcpy(jeu[10].op[0], "A.Vitamin A");
strcpy(jeu[10].op[1], "B.Vitamin B12");
strcpy(jeu[10].op[2], "C.Vitamin C");
strcpy(jeu[10].op[3], "D.Vitamin K");
jeu[10].tb='D';


strcpy(jeu[11].ques, "What is the ancient city of Carthage known for?");
strcpy(jeu[11].op[0], "A.Being a Roman colony from the start");
strcpy(jeu[11].op[1], "B.Being the capital of the Phoenician civilization");
strcpy(jeu[11].op[2], "C.Being a Greek trading post");
strcpy(jeu[11].op[3], "D.Being founded by the Vandals");
jeu[11].tb='B';

strcpy(jeu[12].ques, "Which famous general from Carthage crossed the Alps to fight Rome?");
strcpy(jeu[12].op[0], "A.Hannibal");
strcpy(jeu[12].op[1], "B.Scipio Africanus");
strcpy(jeu[12].op[2], "C.Julius Caesar");
strcpy(jeu[12].op[3], "D.Pyrrhus");
jeu[12].tb='A';

strcpy(jeu[13].ques, "During which period was Tunisia a French protectorate?");
strcpy(jeu[13].op[0], "A.1881–1956");
strcpy(jeu[13].op[1], "B.1900–1945");
strcpy(jeu[13].op[2], "C.1870–1910");
strcpy(jeu[13].op[3], "D.1920–1960");
jeu[13].tb='A';

strcpy(jeu[14].ques, "Who became the first President of independent Tunisia?");
strcpy(jeu[14].op[0], "A.Habib Bourguiba");
strcpy(jeu[14].op[1], "B.Zine El Abidine Ben Ali");
strcpy(jeu[14].op[2], "C.Moncef Marzouki");
strcpy(jeu[14].op[3], "D.Beji Caid Essebsi");
jeu[14].tb='A';

strcpy(jeu[15].ques, "What is the Medina of Tunis known for?");
strcpy(jeu[15].op[0], "A.Modern architecture and skyscrapers");
strcpy(jeu[15].op[1], "B.Historical markets and Islamic architecture");
strcpy(jeu[15].op[2], "C.Industrial zones and ports");
strcpy(jeu[15].op[3], "D.University campuses");
jeu[15].tb='B';


strcpy(jeu[16].ques, "What is the unit of electric current?");
strcpy(jeu[16].op[0], "A.Volt");
strcpy(jeu[16].op[1], "B.Ampere");
strcpy(jeu[16].op[2], "C.Ohm");
strcpy(jeu[16].op[3], "D.Watt");
jeu[16].tb='B';

strcpy(jeu[17].ques, "Newton’s second law of motion states that:");
strcpy(jeu[17].op[0], "A.Every action has an equal and opposite reaction");
strcpy(jeu[17].op[1], "B.Force equals mass times acceleration");
strcpy(jeu[17].op[2], "C.Objects at rest stay at rest unless acted upon");
strcpy(jeu[17].op[3], "D.Energy cannot be created or destroyed");
jeu[17].tb='B';

strcpy(jeu[18].ques, "What is the approximate speed of light in vacuum?");
strcpy(jeu[18].op[0], "A.3×10^6 m/s");
strcpy(jeu[18].op[1], "B.3×10^8 m/s");
strcpy(jeu[18].op[2], "C.3×10^10 m/s");
strcpy(jeu[18].op[3], "D.3×10^5 m/s");
jeu[18].tb='B';

strcpy(jeu[19].ques, "Which particle has a negative charge?");
strcpy(jeu[19].op[0], "A.Proton");
strcpy(jeu[19].op[1], "B.Neutron");
strcpy(jeu[19].op[2], "C.Electron");
strcpy(jeu[19].op[3], "D.Photon");
jeu[19].tb='C';

strcpy(jeu[20].ques, "The phenomenon where light bends as it passes from one medium to another is called:");
strcpy(jeu[20].op[0], "A.Reflection");
strcpy(jeu[20].op[1], "B.Refraction");
strcpy(jeu[20].op[2], "C.Diffraction");
strcpy(jeu[20].op[3], "D.Interference");
jeu[20].tb='B';

strcpy(jeu[21].ques, "Who was the first woman to win a Nobel Prize?");
strcpy(jeu[21].op[0], "A.Rosalind Franklin");
strcpy(jeu[21].op[1], "B.Marie Curie");
strcpy(jeu[21].op[2], "C.Jane Goodall");
strcpy(jeu[21].op[3], "D.Ada Lovelace");
jeu[21].tb='B';

strcpy(jeu[22].ques, "Who became the first female Prime Minister of the United Kingdom?");
strcpy(jeu[22].op[0], "A.Theresa May");
strcpy(jeu[22].op[1], "B.Margaret Thatcher");
strcpy(jeu[22].op[2], "C.Indira Gandhi");
strcpy(jeu[22].op[3], "D.Angela Merkel");
jeu[22].tb='B';

strcpy(jeu[23].ques, "Who was the first woman to fly solo across the Atlantic Ocean?");
strcpy(jeu[23].op[0], "A.Amelia Earhart");
strcpy(jeu[23].op[1], "B.Valentina Tereshkova");
strcpy(jeu[23].op[2], "C.Bessie Coleman");
strcpy(jeu[23].op[3], "D.Harriet Quimby");
jeu[23].tb='A';

strcpy(jeu[24].ques, "Malala Yousafzai is known for her activism in:");
strcpy(jeu[24].op[0], "A.Environmental protection");
strcpy(jeu[24].op[1], "B.Women’s education");
strcpy(jeu[24].op[2], "C.Space exploration");
strcpy(jeu[24].op[3], "D.Medical research");
jeu[24].tb='B';

strcpy(jeu[25].ques, "Who was the first African-American woman elected to the U.S. Congress?");
strcpy(jeu[25].op[0], "A.Shirley Chisholm");
strcpy(jeu[25].op[1], "B.Kamala Harris");
strcpy(jeu[25].op[2], "C.Condoleezza Rice");
strcpy(jeu[25].op[3], "D.Coretta Scott King");
jeu[25].tb='A';

strcpy(jeu[26].ques, "Who directed the movie Inception (2010)?");
strcpy(jeu[26].op[0], "A.Steven Spielberg");
strcpy(jeu[26].op[1], "B.Christopher Nolan");
strcpy(jeu[26].op[2], "C.Quentin Tarantino");
strcpy(jeu[26].op[3], "D.James Cameron");
jeu[26].tb='B';

strcpy(jeu[27].ques, "Which TV series is set in the fictional town of Hawkins, Indiana, and involves supernatural events?");
strcpy(jeu[27].op[0], "A.Stranger Things");
strcpy(jeu[27].op[1], "B.The Witcher");
strcpy(jeu[27].op[2], "C.Breaking Bad");
strcpy(jeu[27].op[3], "D.Westworld");
jeu[27].tb='A';

strcpy(jeu[28].ques, "Which actor plays Tony Stark in the Marvel Cinematic Universe?");
strcpy(jeu[28].op[0], "A.Chris Hemsworth");
strcpy(jeu[28].op[1], "B.Robert Downey Jr");
strcpy(jeu[28].op[2], "C.Chris Evans");
strcpy(jeu[28].op[3], "D.Mark Ruffalo");
jeu[28].tb='B';

strcpy(jeu[29].ques, "The movie Parasite won the Best Picture Oscar in which year?");
strcpy(jeu[29].op[0], "A.2018");
strcpy(jeu[29].op[1], "B.2019");
strcpy(jeu[29].op[2], "C.2020");
strcpy(jeu[29].op[3], "D.2021");
jeu[29].tb='C';

strcpy(jeu[30].ques, "In Game of Thrones, who is known as “The Mother of Dragons”?");
strcpy(jeu[30].op[0], "A.Cersei Lannister");
strcpy(jeu[30].op[1], "B.Arya Stark");
strcpy(jeu[30].op[2], "C.Daenerys Targaryen");
strcpy(jeu[30].op[3], "D.Sansa Stark");
jeu[30].tb='C';


strcpy(jeu[31].ques, "Which vitamin is most abundant in oranges?");
strcpy(jeu[31].op[0], "A.Vitamin A");
strcpy(jeu[31].op[1], "B.Vitamin B12");
strcpy(jeu[31].op[2], "C.Vitamin C");
strcpy(jeu[31].op[3], "D.Vitamin D");
jeu[31].tb='C';

strcpy(jeu[32].ques, "Sushi is a traditional dish from which country?");
strcpy(jeu[32].op[0], "A.China");
strcpy(jeu[32].op[1], "B.Japan");
strcpy(jeu[32].op[2], "C.Korea");
strcpy(jeu[32].op[3], "D.Thailand");
jeu[32].tb='B';

strcpy(jeu[33].ques, "Which of the following is a type of pasta?");
strcpy(jeu[33].op[0], "A.Brie");
strcpy(jeu[33].op[1], "B.Fettuccine");
strcpy(jeu[33].op[2], "C.Gouda");
strcpy(jeu[33].op[3], "D.Ciabatta");
jeu[33].tb='B';

strcpy(jeu[34].ques, "What is the main ingredient in guacamole?");
strcpy(jeu[34].op[0], "A.Tomato");
strcpy(jeu[34].op[1], "B.Avocado");
strcpy(jeu[34].op[2], "C.Onion");
strcpy(jeu[34].op[3], "D.Pepper");
jeu[34].tb='B';

strcpy(jeu[35].ques, "Which grain is used to make traditional couscous?");
strcpy(jeu[35].op[0], "A.Rice");
strcpy(jeu[35].op[1], "B.Barley");
strcpy(jeu[35].op[2], "C.Wheat");
strcpy(jeu[35].op[3], "D.Corn");
jeu[35].tb='C';


strcpy(jeu[36].ques, "Who was assassinated in Sarajevo in 1914, an event that triggered World War I?");
strcpy(jeu[36].op[0], "A.Winston Churchill");
strcpy(jeu[36].op[1], "B.Archduke Franz Ferdinand");
strcpy(jeu[36].op[2], "C.Tsar Nicholas II");
strcpy(jeu[36].op[3], "D.Gavrilo Princip");
jeu[36].tb='B';

strcpy(jeu[37].ques, "Which U.S. President was assassinated in Dallas, Texas in 1963?");
strcpy(jeu[37].op[0], "A.John F. Kennedy");
strcpy(jeu[37].op[1], "B.Abraham Lincoln");
strcpy(jeu[37].op[2], "C.James Garfield");
strcpy(jeu[37].op[3], "D.William McKinley");
jeu[37].tb='A';

strcpy(jeu[38].ques, "Who was the civil rights leader assassinated in Memphis in 1968?");
strcpy(jeu[38].op[0], "A.Malcolm X");
strcpy(jeu[38].op[1], "B.Martin Luther King Jr.");
strcpy(jeu[38].op[2], "C.Medgar Evers");
strcpy(jeu[38].op[3], "D.Rosa Parks");
jeu[38].tb='B';

strcpy(jeu[39].ques, "Which Indian leader was assassinated in 1948 by a Hindu nationalist?");
strcpy(jeu[39].op[0], "A.Mahatma Gandhi");
strcpy(jeu[39].op[1], "B.Jawaharlal Nehru");
strcpy(jeu[39].op[2], "C.Indira Gandhi");
strcpy(jeu[39].op[3], "D.Rajendra Prasad");
jeu[39].tb='A';

strcpy(jeu[40].ques, "Which Guatemalan revolutionary figure was assassinated in 1953?");
strcpy(jeu[40].op[0], "A.Fidel Castro");
strcpy(jeu[40].op[1], "B.Che Guevara");
strcpy(jeu[40].op[2], "C.Jacobo Árbenz");
strcpy(jeu[40].op[3], "D.Augusto Pinochet");
jeu[40].tb='C';

strcpy(jeu[41].ques, "Which American political activist was assassinated in Utah in 2025?");
strcpy(jeu[41].op[0], "A.Ben Shapiro");
strcpy(jeu[41].op[1], "B.Charlie Kirk");
strcpy(jeu[41].op[2], "C.Tucker Carlson");
strcpy(jeu[41].op[3], "D.Candace Owens");
jeu[41].tb='B';


strcpy(jeu[42].ques, "Who was the prominent Tunisian labor union leader assassinated in 1952?");
strcpy(jeu[42].op[0], "A.Habib Bourguiba");
strcpy(jeu[42].op[1], "B.Farhat Hached");
strcpy(jeu[42].op[2], "C.Mohamed Bouazizi");
strcpy(jeu[42].op[3], "D.Salah Ben Youssef");
jeu[42].tb='B';

strcpy(jeu[43].ques, "Which Tunisian politician and independence activist was assassinated in 1957?");
strcpy(jeu[43].op[0], "A.Mohamed Bouazizi");
strcpy(jeu[43].op[1], "B.Salah Ben Youssef");
strcpy(jeu[43].op[2], "C.Farhat Hached");
strcpy(jeu[43].op[3], "D.Ali Belhouane");
jeu[43].tb='B';

strcpy(jeu[44].ques, "Mohamed Bouazizi’s death in 2011 is widely seen as the catalyst for which event?");
strcpy(jeu[44].op[0], "A.Tunisian Revolution / Jasmine Revolution");
strcpy(jeu[44].op[1], "B.Independence of Tunisia");
strcpy(jeu[44].op[2], "C.Establishment of the National Constituent Assembly");
strcpy(jeu[44].op[3], "D.Adoption of the Tunisian Constitution");
jeu[44].tb='A';

strcpy(jeu[45].ques, "Farhat Hached was a leader of which Tunisian organization before his assassination?");
strcpy(jeu[45].op[0], "A.UGTT (Tunisian General Labour Union)");
strcpy(jeu[45].op[1], "B.Ennahda Movement");
strcpy(jeu[45].op[2], "C.Neo-Destour Party");
strcpy(jeu[45].op[3], "D.Tunisian National Guard");
jeu[45].tb='A';

strcpy(jeu[46].ques, "Salah Ben Youssef, a Tunisian political leader, was assassinated abroad in which country?");
strcpy(jeu[46].op[0], "A.France");
strcpy(jeu[46].op[1], "B.Syria");
strcpy(jeu[46].op[2], "C.Egypt");
strcpy(jeu[46].op[3], "D.Libya");
jeu[46].tb='A';


strcpy(jeu[47].ques, "Which country has the highest number of official languages recognized in its constitution?");
strcpy(jeu[47].op[0], "A.India");
strcpy(jeu[47].op[1], "B.South Africa");
strcpy(jeu[47].op[2], "C.Switzerland");
strcpy(jeu[47].op[3], "D.Bolivia");
jeu[47].tb='D';

strcpy(jeu[48].ques, "Which country does not have a land border with any other nation?");
strcpy(jeu[48].op[0], "A.Madagascar");
strcpy(jeu[48].op[1], "B.New Zealand");
strcpy(jeu[48].op[2], "C.Japan");
strcpy(jeu[48].op[3], "D.All of the above");
jeu[48].tb='D';

strcpy(jeu[49].ques, "Which country has the longest continuous coastline in the world?");
strcpy(jeu[49].op[0], "A.United States");
strcpy(jeu[49].op[1], "B.Australia");
strcpy(jeu[49].op[2], "C.Canada");
strcpy(jeu[49].op[3], "D.Russia");
jeu[49].tb='C';

strcpy(jeu[50].ques, "Which country’s territory spans two continents?");
strcpy(jeu[50].op[0], "A.Russia");
strcpy(jeu[50].op[1], "B.Turkey");
strcpy(jeu[50].op[2], "C.Egypt");
strcpy(jeu[50].op[3], "D.All of the above");
jeu[50].tb='B';

strcpy(jeu[51].ques, "Which country is the largest producer of rare earth elements, critical for electronics and green technologies?");
strcpy(jeu[51].op[0], "A.China");
strcpy(jeu[51].op[1], "B.United States");
strcpy(jeu[51].op[2], "C.Australia");
strcpy(jeu[51].op[3], "D.Democratic Republic of the Congo");
jeu[51].tb='A';

strcpy(jeu[52].ques, "Which country has the highest number of time zones including overseas territories?");
strcpy(jeu[52].op[0], "A.United States");
strcpy(jeu[52].op[1], "B.France");
strcpy(jeu[52].op[2], "C.Russia");
strcpy(jeu[52].op[3], "D.China");
jeu[52].tb='B';

strcpy(jeu[53].ques, "Which country is the only one whose name starts and ends with the same letter in English and is also in Africa?");
strcpy(jeu[53].op[0], "A.Algeria");
strcpy(jeu[53].op[1], "B.Angola");
strcpy(jeu[53].op[2], "C.Eritrea");
strcpy(jeu[53].op[3], "D.Egypt");
jeu[53].tb='C';

strcpy(jeu[54].ques, "Which country has the largest proportion of its land below sea level?");
strcpy(jeu[54].op[0], "A.Netherlands");
strcpy(jeu[54].op[1], "B.Denmark");
strcpy(jeu[54].op[2], "C.Belgium");
strcpy(jeu[54].op[3], "D.Maldives");
jeu[54].tb='A';

strcpy(jeu[55].ques, "Which country was the first in the world to grant women the right to vote?");
strcpy(jeu[55].op[0], "A.United States");
strcpy(jeu[55].op[1], "B.New Zealand");
strcpy(jeu[55].op[2], "C.Finland");
strcpy(jeu[55].op[3], "D.Australia");
jeu[55].tb='B';

strcpy(jeu[56].ques, "Which country has the most neighboring countries?");
strcpy(jeu[56].op[0], "A.China");
strcpy(jeu[56].op[1], "B.Russia");
strcpy(jeu[56].op[2], "C.Germany");
strcpy(jeu[56].op[3], "D.Brazil");
jeu[56].tb='A';

strcpy(jeu[57].ques, "Which country won the FIFA World Cup in 2018?");
strcpy(jeu[57].op[0], "A.Brazil");
strcpy(jeu[57].op[1], "B.Germany");
strcpy(jeu[57].op[2], "C.France");
strcpy(jeu[57].op[3], "D.Argentina");
jeu[57].tb='C';

strcpy(jeu[58].ques, "Who is known as 'The King of Football'?");
strcpy(jeu[58].op[0], "A.Lionel Messi");
strcpy(jeu[58].op[1], "B.Cristiano Ronaldo");
strcpy(jeu[58].op[2], "C.Pele");
strcpy(jeu[58].op[3], "D.Diego Maradona");
jeu[58].tb='C';

strcpy(jeu[59].ques, "Which club has won the most UEFA Champions League titles?");
strcpy(jeu[59].op[0], "A.Real Madrid");
strcpy(jeu[59].op[1], "B.Barcelona");
strcpy(jeu[59].op[2], "C.AC Milan");
strcpy(jeu[59].op[3], "D.Liverpool");
jeu[59].tb='A';

strcpy(jeu[60].ques, "Who won the Ballon d'Or in 2021?");
strcpy(jeu[60].op[0], "A.Lionel Messi");
strcpy(jeu[60].op[1], "B.Cristiano Ronaldo");
strcpy(jeu[60].op[2], "C.Robert Lewandowski");
strcpy(jeu[60].op[3], "D.Kylian Mbappé");
jeu[60].tb='A';

strcpy(jeu[61].ques, "Which country hosted the 2014 FIFA World Cup?");
strcpy(jeu[61].op[0], "A.Brazil");
strcpy(jeu[61].op[1], "B.Russia");
strcpy(jeu[61].op[2], "C.South Africa");
strcpy(jeu[61].op[3], "D.Germany");
jeu[61].tb='A';
strcpy(jeu[62].ques, "Which component of the operating system decides which process uses the CPU?");
strcpy(jeu[62].op[0], "A.The scheduler");
strcpy(jeu[62].op[1], "B.The memory manager");
strcpy(jeu[62].op[2], "C.The kernel driver");
strcpy(jeu[62].op[3], "D.The file system manager");
jeu[62].tb = 'A';

strcpy(jeu[63].ques, "Which empire created the famous Code of Hammurabi?");
strcpy(jeu[63].op[0], "A.The Roman Empire");
strcpy(jeu[63].op[1], "B.The Babylonian Empire");
strcpy(jeu[63].op[2], "C.The Assyrian Empire");
strcpy(jeu[63].op[3], "D.The Hittite Empire");
jeu[63].tb = 'B';

strcpy(jeu[64].ques, "Which gas is mainly responsible for the natural greenhouse effect?");
strcpy(jeu[64].op[0], "A.Carbon dioxide (CO2)");
strcpy(jeu[64].op[1], "B.Methane (CH4)");
strcpy(jeu[64].op[2], "C.Water vapor (H2O)");
strcpy(jeu[64].op[3], "D.Nitrous oxide (N2O)");
jeu[64].tb = 'C';




}

void interface()
{
    printf("\033[36m._._._._._._._._._._._._._._._._._._._._.\n");
    printf("_______________QUIZ GAME _______________\n");
    printf("._._._._._._._._._._._._._._._._._._._._.\n");
    printf("___________TRAIN YOUR BRAIN DAILY________\n");
    printf("._._._._._._._._._._._._._._._._._._._._.\n");
    printf("___________TRACK YOUR PROGRESS___________\n");
    printf("._._._._._._._._._._._._._._._._._._._._.\n");
    printf("!!!!!!!!!!!BECOME A MILLIONNAIRE!!!!!!!!!\n");
    printf("._._._._._._._._._._._._._._._._._._._._.\n");
    printf("YOU CANNOT WIN MONEY UNTILL YOU CREATE AN ACCOUNT\033[0m\n");
printf("\n");
printf("\n");
}

void menu()
{
    char press;
    while(1)
    {

     printf("YOUR CHOICE :\n");
     scanf(" %c",&press);
    switch (toupper(press))
    {
        case('H') : help();
        break;
        case('V'):show_score();
        break;
        case('R'):show_record();
        break;
        case('S'):remplir_quest(jeu);   // charge toutes les questions
                  premier_manche();
                  grand_challenge();
                  break;
        case('Q'):quit();
                  return;
        default :
                    printf("CHOOSE ONE OF THE LETTERS ABOVE \n");
                    break;
    }
    };


}

void affichage_menu()
{
   printf("__________________________________________\n");
    printf("|                                         |\n");
    printf("|  ______________MENU_________________    |\n");
    printf("| ~>PRESS S TO START THE GAME.            |\n");
    printf("| ~>PRESS V TO SEE YOUR SCORE             |\n");
    printf("| ~>PRESS R TO SEE THE RECORD             |\n");
    printf("| ~>PRESS H FOR HELP                      |\n");
    printf("| ~>PRESS Q TO QUIT                       |\n");
    printf("|_________________________________________|\n");
    printf("                                              \n");
    printf("                                              \n");
}

int main()
{
    int i;
    interface();
    account();
    affichage_menu();
    menu();


    return 0;

}

void account()
{
    char acc;

    printf("~~~~~~PRESS C TO CREATE YOUR ACCOUNT~~~~~\n");
    printf("~~~~~~PRESS G TO ENTER AS A GUEST~~~~~\n");
    scanf(" %c",&acc);
    system("cls");
    switch(toupper(acc))
    {
        case('C'):
            do
    {
        printf("********************************************\n");
        printf("*PLEASE ENTER YOUR NAME OR YOUR NICKNAME:  *\n");
        printf("********************************************\n");
        scanf("%s",name);
        system("cls");
    }while(strlen(name)>50);
    do
    {
         printf("********************************************\n");
         printf("************ENTER YOYR AGE:*****************\n");
         printf("********************************************\n");
         scanf("%d",&age);
         system("cls");
    }while (age<17);
        printf("HELLO %s ! WELCOME TO THE GAME \n",name);
        printf("\n");
        break;
        case('G'):printf("HELLO GUEST !! WELCOME TO THE GAME \n");
        printf("\n");
        remplir_quest(jeu);
        premier_manche();
        exit(0);
        break;
    }
}

void help()
{
    char choice;
    int choix;
    float rating;
    char feedback[500];
    char continuer1 = 'O';

    while (1)
    {
        printf("**************SETTINGS****************\n");
        printf("~>PRESS(A)TO KNOW ABOUT THE GAME\n");
        printf("~>PRESS(B)TO KNOW THE RULES\n");
        printf("~>PRESS(C)TO SUPPORT AND FEEDBACK\n");
        printf("~>PRESS(D) TO RETURN TO THE MENU \n");
        scanf(" %c", &choice);

        switch (toupper(choice))
        {
        case 'A':
            printf("------ABOUT THE GAME--------\n");
        printf("This game consists of asking questions from different categories and different levels.");
        printf("The user must answer these questions correctly to progress from the first round, which is the warm-up round, to the second round, known as the challenge round, where the user can win real money simply by answering our advanced questions correctly.");
        printf("For each correct answer, the user can collect points , and the game ends once the total amount collected reaches age*1000");
        printf("**********PLEASE NOTE********\n");
        printf("In the first round, the user must answer 9 out of 12 questions correctly to advance to the second round");
        printf("In the second round, a single incorrect answer causes the user to lose all the money accumulated and restart the game from the first round\n else he would continue to play if he chooses to pass to the risk round ");
        printf("\n");
        printf("\n");
            break;

        case 'B':
            printf("----------THE MAIN RULES--------------\n");
        printf("1.Players must read and accept all game rules before starting the quiz.\n");
        printf("2.The game must be played individually; no external assistance is allowed.\n");
        printf("3.Any attempt to cheat will result in immediate disqualification\n");
        printf("4.Each question must be answered within the allotted time limit\n");
        printf("5.Points or rewards are granted only for correct answers.\n");
        printf("6.In advanced rounds, one incorrect answer may result in losing accumulated points or rewards.\n");
        printf("7.Harassment, misuse, or exploitation of the game system is prohibited.");
        printf("8.The game is not responsible for data loss caused by poor connectivity or device malfunction.\n");
        printf("9.Real-money rewards, if available, require identity verification.\n");
        printf("10.Any interruption, logout, or technical issue may reset the reward counter depending on the game’s terms.\n");
        printf("\n");
        printf("\n");
            break;

        case 'C':
            printf("------SUPPORT AND FEEDBACK--------\n");
            printf("~>PRESS 1 TO RATE OUR GAME \n");
            printf("~>PRESS 2 TO REPORT A BUG \n");
            printf("~>PRESS 3 TO CONTACT US \n");
            scanf("%d", &choix);

            switch (choix)
            {
            case 1:
                printf("YOUR RATING:\n");
                scanf("%f", &rating);
                printf("You rated us %.1f!\n", rating);
                system("cls");
                break;

            case 2:
                printf("HELP US IMPROVE\n");
                printf("YOUR FEEDBACK:\n");
                scanf(" %[^\n]",feedback);
                system("cls");
                break;

            case 3:
                printf("------------CONTACT SUPPORT----------------\n");
                printf("GET HELP WITH ACCOUNT OR TECHNICAL ISSUES\n");
                sleep(4);
                system("cls");
                break;

            default:
                printf("INVALID CHOICE\n");
                break;
            }
            break;

        case 'D':
            affichage_menu();
            sleep(5);
            system("cls");
            return; // retourne au menu
            break;

        default:
            printf("INVALID CHOICE\n");
            break;
        }
    }
}

void quit()
{
    system("cls");
    printf("THANK YOU FOR PLAYING!\n");
    exit(0); // termine le programme
}
