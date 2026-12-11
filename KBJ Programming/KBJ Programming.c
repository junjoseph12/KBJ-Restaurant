#include <stdio.h> // provide sa pag input og output
#include <string.h> // para maka manipulate sa strings
#include <windows.h> // header file para sa windows og mo provide sa functions para maka interact siya sa windows API(Application Programming Interface)
#include <time.h> // para maka provide sa functions na date og time
#include <conio.h> // para maka provide sa console input og output like getch og clrscr

#define MAX_DISH 15 // limit sa dish
#define MAX_SIDE_DISH 15 // limit sa side dish
#define MAX_SOFT_DRINKS 10 // limit sa soft drinks
#define MAX_BEER 10 // limit sa beer
#define MAX_JUICE 10 // limit sa juice
#define MAX_USER_ACCOUNT 5 // limit sa account

// mao ning mga function ga declare ta para mo call nalang ta largo gamit ni sa pag back sa program niya dali ra ma ilhan kung sa asa na
void welcome();
void MainMenu();
void menu();
void order_menu();
void admin_menu();
void add_account();
void owner_menu();
void date_product();
void modify_price_menu();
void modify_dish();
void modify_side_dish();
void modify_drinks_menu();
void modify_soft_drinks();
void modify_beer();
void modify_juice();
void owner_add_product();
void add_dish_data();
void add_side_dish_data();
void add_soft_drinks_data();
void add_beer_data();
void add_juice_data();
void owner_delete_product();
void delete_dish_data();
void delete_side_dish_data();
void delete_soft_drinks_data();
void delete_beer_data();
void delete_juice_data();
void clearBuffer();
void view_sales();



/*kaning struct mao ning structure
kanag struct/structure kay mura nag container na naay pangalan niya naay sud variables pwede daghan pwde di */

// kanag struct dish gi declare ko na para naa siya duha ka variable na dish_name og dish_price
// bali e group
struct Dish{
     char dish_name[50]; // ngari ma store ang pangalan sa product niya limit sa iyang characters kay 50
     int dish_price; // ngari ma store ang price sa atong product
  };

// kanag struct SideDish gi declare ko na para naa siya duha ka variable na side_dish_name og side_dish_price
struct SideDish{
     char Side_dish_name[50];  // ngari ma store ang pangalan sa product niya limit sa iyang characters kay 50
     int Side_dish_price; // ngari ma store ang price sa atong product
  };

struct Drink{
     char soft_drinks_name[50]; // ngari ma store ang pangalan sa product niya limit sa iyang characters kay 50
     char drinks_size[20]; // ngari ma store ang pangalan sa size sa atong product niya limit sa iyang characters kay 20 gi tuyo ko na naay size kay tungod sa product na naay 1 liter or 12oz
     int soft_drinks_price;  // ngari ma store ang price sa atong product
     int soft_drinks_stocks; // ngari e store ang supply sa drinks
  };

struct  Beer{
     char beers_name[50];
     char beers_size[50];
     int beers_price;
     int beers_stock; // ngari e store ang supply sa beer
  };

struct Juice{
     char juices_name[50]; // ngari ma store ang pangalan sa product niya limit sa iyang characters kay 50
     int juices_price; // ngari ma store ang pangalan sa size sa atong product niya limit sa iyang characters kay 20 gi tuyo ko na naay size kay tungod sa product na naay 1 liter or 12oz
     int juices_stocks; // ngari e store ang supply sa juice
  };

// kanag struct purchaseOrder kay ni declare ko ana para sa view earn niya naay tulo ka variable name, total order, date
struct purchaseOrder{
    char name[20];
    float totalOrder;
    char date[26];
  };

// kani na struct para user nalang akong e call og unsa nga type e sudlang ang
struct User{
    char acc_username[50];
    char acc_password[50];
};

struct workersacc{

    char username[50];
    char password[50];

};

//ga declare para dali ra e call og dili permi mag declare
struct User user;

//same japon
struct workersacc acc;

//kani same japon user pero gi ilsdan nko ang name to tempuser para maka compare ko sa save na daan og sa pag create gamit sad siya sa pag log in
struct User tempUser;

// kani same japon pero gi ilisan lang nako name og order para dali ma call
struct purchaseOrder order;

  struct Dish dishs[MAX_DISH]; // kani same japon ga declare ko na mahimong dishs para maka hold siya sa unsay naa sa structure niya, niya gi limit to 15 max ra
  int dish_count = 0; // kani ni declare na ang count kay 0 pa if naay sud ma 1 nana niya kung ma reach nas limit which is 15 dili naka ka add

  struct SideDish side_dishs[MAX_SIDE_DISH]; // same explanation sa struct Dish dishs
  int side_dish_count = 0; // same explanation sa struct Dish dishs

  struct Drink softsdrinks[MAX_SOFT_DRINKS];  // same explanation sa struct Dish dishs
  int soft_drinks_count = 0; // same explanation sa struct Dish dishs

  struct Beer beers[MAX_BEER]; // same explanation sa struct Dish dishs
  int beer_count = 0; // same explanation sa struct Dish dishs

  struct Juice juices[MAX_JUICE]; // same explanation sa struct Dish dishs
  int juice_count = 0;  // same explanation sa struct Dish dishs

/*kani mao nani ang file heading ga declare kog void para e function call malang mako dili nalang mag tagsa2 TYPE SA fopen*/
void save_dish(){

    //declare para ma open ang dish na file(automatic ra create) niya suwaton dayon kung unsa imong gi input
    // fopen mean file open
    FILE *dishfile = fopen("dish.txt", "w");

     //declare para ma open ang dish na file(automatic ra create) niya suwaton dayon kung unsa imong gi input
    //niya kanag FILE kay mura nag data type(int, float, char) niya kang * pointer na siya na maka hold sa e address nimo na memory, murag int name; niya kanang name kay dishfile na
    //kanag fopen ga command ka na e open si dish.txt(mao ning name sa txt file nimo) niya in w mode which write mode kumbaga e suwat niya
    if(dishfile == NULL){
        printf("Error opening file for writing.\n");
        return;
    }

    //ngari na siya mo suwat ang imong gi pang input
    //ang dish name og dish price
    /*kung ma hibong mo nganong ga for ta niya ga while sa read kay e suwat ra man nato gud bali mag declare ra ka kung unsay e suwat niya kutob ra sa limit*/
    //fprintf mean file printf kay gi suwat man nato
    for(int i = 0; i < dish_count; ++i){
        fprintf(dishfile, "%s %d\n", dishs[i].dish_name, dishs[i].dish_price);
    }

    //need ni para e close ang file ig human gamit
    // ni declare na e close ig human og suwat
    fclose(dishfile);
}

void read_dish(){

    //e open na niya ang file niya basahon
   // ngari same japon ga declare ta sa dishfile niya e open(fopen) ang txt file(dish.txt) niya kanang r mao nang read mode
   // fopen mean file open
   FILE *dishfile = fopen("dish.txt", "r");

    //ngari japon e check niya kung succesful ba ang pag open sa file
    if(dishfile == NULL){
        printf("Error opening file for reading.\n");
        return;
    }

    //ngari na niya e read, kanag naay == 2 mao nang need niya basahon tong duha ka dish(name og price)
    //kanag dish_count kay e count  niya pila kabouk dish ang naa niya ngadto ra sa limit kutob
    //mo read japon bisag di mag case 1 niya ngadto na mahibawan kung limit na ba or di inig case 2
    /*ngari kay ga read man ta maong while kay need siya mo read ug duha which is katong name og price una mo adto sa second na line*/
    //fscanf mean file scanf kay gi read man nato
    while(fscanf(dishfile, "%s %d", dishs[dish_count].dish_name, &dishs[dish_count].dish_price) == 2){
       dish_count++;
          }

    //niya e close ig human basa sa file
    fclose(dishfile);
}

void save_side_dish(){

    FILE *sidedishfile = fopen("sidedish.txt", "w");

    if(sidedishfile == NULL){
        printf("Error opening file for writing.\n");
        return;
    }

    for(int i = 0; i < side_dish_count; ++i){
        fprintf(sidedishfile, "%s %d\n", side_dishs[i].Side_dish_name, side_dishs[i].Side_dish_price);
    }

    fclose(sidedishfile);
}

void read_side_dish(){

   FILE *sidedishfile = fopen("sidedish.txt", "r");

    if(sidedishfile == NULL){
        printf("Error opening file for reading.\n");
        return;
    }

    // ngari e loop hangtod sa max nga dish(sa una na dish if less than niya true e loop hangtod ma equal niya naa may && which is mao tong basahon)
    // ngari e chck niya if limit na ba or di, niya e chck na ang and data if duha(== 2) ba na una mo new line sa pag read
     // kanag fscanf kay e kuha niya ang naa sa file which is unsa imong gi pang input niya e copy japon niya ang specified format na naa sa file
     while (side_dish_count < MAX_SIDE_DISH && fscanf(sidedishfile, "%s %d", side_dishs[side_dish_count].Side_dish_name, &side_dishs[side_dish_count].Side_dish_price) == 2) {
        side_dish_count++;
    }

    fclose(sidedishfile);
}

void save_soft_drinks(){

    FILE *softdrinksfile = fopen("softdrinks.txt", "w");

    if(softdrinksfile == NULL){
        printf("Error opening file for writing.\n");
        return;
    }

    // ngrai mahibong mo nganong naay | ingani mao ning e butang na ngara ra kutob ang name or size
    for(int i = 0; i < soft_drinks_count; ++i){
        fprintf(softdrinksfile, "%s|%s|%d|%d\n", softsdrinks[i].soft_drinks_name, softsdrinks[i].drinks_size, softsdrinks[i].soft_drinks_price, softsdrinks[i].soft_drinks_stocks);
    }

    fclose(softdrinksfile);
}

void read_soft_drinks(){

   FILE *softdrinksfile = fopen("softdrinks.txt", "r");

    if(softdrinksfile == NULL){
        printf("Error opening file for reading.\n");
        return;
    }

    //ngari if mahibong mo nganong naay ingani "%49[^|]|%19[^|]|%d ang kanag %49[^|] e read niya ang 49 characters pero dili apilon ang | niya same japon sa %19[^|]
     // fscanf same japon mo read hangtud ma succesfull ang pag read niya e specified ang format.
    while (fscanf(softdrinksfile, "%49[^|]|%19[^|]|%d|%d\n", softsdrinks[soft_drinks_count].soft_drinks_name, softsdrinks[soft_drinks_count].drinks_size, &softsdrinks[soft_drinks_count].soft_drinks_price, &softsdrinks[soft_drinks_count].soft_drinks_stocks) == 4) {
        soft_drinks_count++;
    }

    fclose(softdrinksfile);
}

void save_beer(){

    FILE *beersfile = fopen("beers.txt", "w");

    if(beersfile == NULL){
        printf("Error opening file for writing.\n");
        return;
    }

    //same japon
    // ngrai mahibong mo nganong naay | ingani mao ning e butang na ngara ra kutob ang name or size
    for(int i = 0; i < beer_count; ++i){
        fprintf(beersfile, "%s|%s|%d|%d\n", beers[i].beers_name, beers[i].beers_size, beers[i].beers_price, beers[i].beers_stock);
    }
    fclose(beersfile);
}

void read_beer(){

   FILE *beersfile = fopen("beers.txt", "r");

    if(beersfile == NULL){
        printf("Error opening file for reading.\n");
        return;
    }

     //ngari if mahibong mo nganong naay ingani "%49[^|]|%19[^|]|%d ang kanag %49[^|] e read niya ang 49 characters pero dili apilon ang | niya same japon sa %19[^|]
    // fscanf same japon mo read hangtud ma succesfull ang pag read niya e specified ang format.
    while(fscanf(beersfile, "%49[^|]|%19[^|]|%d|%d\n", beers[beer_count].beers_name, beers[beer_count].beers_size, &beers[beer_count].beers_price, &beers[beer_count].beers_stock) == 4){
       beer_count++;
          }

    fclose(beersfile);
}

void save_juice(){

    FILE *juicesfile = fopen("juices.txt", "w");

    if(juicesfile == NULL){
        printf("Error opening file for writing.\n");
        return;
    }

    for(int i = 0; i < juice_count; ++i){
        fprintf(juicesfile, "%s %d %d\n", juices[i].juices_name, juices[i].juices_price, juices[i].juices_stocks);
    }
    fclose(juicesfile);
}

void read_juice(){

   FILE *juicesfile = fopen("juices.txt", "r");

    if(juicesfile == NULL){
        printf("Error opening file for reading.\n");
        return;
    }

    //kung mahinong mo nganogn wa nay | kay tulo ra iyang kuhaon ang name og price di pariha sa uban nga naay size
    while(fscanf(juicesfile, "%s %d %d\n", juices[juice_count].juices_name, &juices[juice_count].juices_price, &juices[juice_count].juices_stocks) == 3){
       juice_count++;
          }

    fclose(juicesfile);
}


void clearBuffer() {
    int c; // kani ang gamit ani kay pag read sa characters imong gi pang input mao nang dili siya char
    while ((c = getchar()) != '\n' && c != EOF); // kani e loop hangtod mahuman or wa nay sud ang file
    //kanag getchar kay e read ang single character from gi pang input nimo
    // e check ang character na naay new line
    // ang kanang EOF kay END OF FILE na e read niya hangtod wa nay sud ang file
}

int main(){

    read_dish();
    read_soft_drinks();
    read_beer();
    read_juice();
    welcome();
    return 0;
}

// kani ang loading screen ra ni
void welcome(){
  printf("                  ==============================          \n");
  printf("                               KJB        \n ");
  printf("                           Restaurant         \n ");
  printf("                 ==============================          \n\n");
  printf("\n");
  printf("\n");

  for(int i=1; i>0; i--)
        {
            printf("\t                   W");// gi loop para mo print ang w
            Sleep(150); // niya only for 150 sec
        }
  for(int i=1; i>0; i--)
        {
            printf("E"); //same ra diri
            Sleep(150);
        }
  for(int i=1; i>0; i--)
        {
            printf("L");
            Sleep(150);
        }
  for(int i=1; i>0; i--)
        {
            printf("C");
            Sleep(150);
        }
  for(int i=1; i>0; i--)
        {
            printf("O");
            Sleep(150);
        }
  for(int i=1; i>0; i--)
        {
            printf("M");
            Sleep(150);
        }
  for(int i=1; i>0; i--)
        {
            printf("E");
            Sleep(150);
        }
   for(int i=3; i>0; i--)
        {
            printf("!");
            Sleep(150);
        }
  printf("\n");
  printf("\n");
  printf("\n");
  printf("                  ==============================          \n\n");
  printf("\t          Press 'Enter' to continue... ");
                      getch();//meaning aning getch kay bisag unsa nga key na imo input kay iya japun basahon as true mura rag scanf ba
                      system("cls"); //mean sa cls clear screen para kani ray makita ig punta sa next kato ra sad makita

      MainMenu();// return siya sa main menu
}

void MainMenu(){

   int main_menu_choice;

  printf("                  ==============================          \n");
  printf("                               KJB        \n ");
  printf("                           Restaurant         \n ");
  printf("                 ==============================          \n\n");
  printf("\n");
  printf("\n");
  printf("\t\t\t    LOADING\n");
  printf("\t\t\t  PLEASE WAIT");
  for(int i=3; i>0; i--)
        {
            printf("."); // print og .
            Sleep(500); // 500 sec
        }
  system("cls");

  do{
  printf("                  ==============================          \n");
  printf("                               KJB        \n ");
  printf("                        Restaurant MENU        \n ");
  printf("                 ==============================          \n\n");
  printf("\t\t [1] -> Cashier Menu\n");
  printf("\t\t [2] -> Admin\n");
  printf("\t\t [3] -> Exit\n\n");
  printf("                  ==============================          \n");
  time_t t; // mao ning gamit sa time.h niya kanag time_t kay mura ra nag int og double etc.
  time(&t);
  printf("\t\t     %s", ctime(&t)); // ctime mean current time
  printf("                  ==============================          \n");
  printf("\t           Please Enter Your Choice: ");
  scanf("%d", &main_menu_choice);
  system("cls"); // vlear screen
  printf("                  ==============================          \n");
  printf("                               KJB        \n ");
  printf("                           Restaurant         \n ");
  printf("                 ==============================          \n\n");
  printf("\t\t\t    LOADING\n");
  printf("\t\t\t  PLEASE WAIT");
  for(int i=3; i>0; i--)
        {
            printf(".");
            Sleep(500);
        }
  system("cls");

  switch(main_menu_choice){
    case 1:
        menu();//customer
        return;
      break;

    case 2:
        admin_menu(); // for admin
        return;
      break;
   }
}while(main_menu_choice != 3);
}

//customer
void menu(){

  char username[50];
  char password[50];

  do{

   system("cls");
   printf("                  ==============================          \n");
   printf("                               KJB        \n ");
   printf("                           Restaurant         \n ");
   printf("                 ==============================          \n\n");
   printf("\t          ==============================          \n");
   printf("\t                  CASHIER LOGIN    \n");
   printf("\t          ==============================          \n\n");
   printf("\t           Enter Username: ");
   scanf("%s", &acc.username);
   printf("\t           Enter Password: ");
   scanf("%s", &acc.password);

   //e open ang account fopen(file open)
   FILE *accountfile = fopen("accountUsers.txt", "r");

   // e scan siya file scanf ang na store nga gi pang input sa register niya if manang loop
   while(fscanf(accountfile, "%s %s", user.acc_username, user.acc_password) != EOF){
        // ari dayon siya niya e strcmp ( string compare) sa username og user.acc_username(ang gi input sa login niya e compare sa na save na account)
        //same japon sa pass if
        // return dayon sa zero kung true
        if ((strcmp(acc.username, user.acc_username) == 0) && (strcmp(acc.password, user.acc_password) == 0)){
            // kung true e close ang account file niya procced sa log in successful
            fclose(accountfile);
            system("cls");
  printf("                  ==============================          \n");
  printf("                               KJB        \n ");
  printf("                           Restaurant         \n ");
  printf("                 ==============================          \n\n");
  printf("\n\n\t           Login successful!");
            for(int i=3; i>0; i--){
                 printf(".");
                 Sleep(300);
             }
            order_menu();// return sa order menu
            return;
        }
     }

     // close ang file fclose mean file close
     // if failed ang pag log in notif ang user na login failed
   fclose(accountfile);
   system("cls");
   printf("                  ==============================          \n");
   printf("                               KJB        \n ");
   printf("                           Restaurant         \n ");
   printf("                 ==============================          \n\n");
    printf("\n\n\t     Login failed. Invalid username or password");
    for(int i=3; i>0; i--) {
            printf(".");
            Sleep(300);
        }

  }while(1);

}

void order_menu(){


  int menu_choice, DishChoice, SideDishChoice, quanSideDish, quanDrinks, again, quanDish, exit, DrinkChoice;
  float money, totalDish = 0, totalSide = 0, totalsoftdrink = 0, totalOrder, totalDrink, totalDishOrder, totalSideDishOrder, totalSideDish;
  int purchasedItems[MAX_DISH] = {0};
  int purchasedSideItems[MAX_SIDE_DISH] = {0};
  int purchasedDrinksItems[MAX_SOFT_DRINKS] = {0};
  char name[20];
  char stock[20];

    do{

  system("cls");
  printf("                  ==============================          \n");
  printf("                               KJB        \n ");
  printf("                           Restaurant        \n ");
  printf("                 ==============================          \n\n");
  printf("\t          ==============================          \n");
  printf("\t                    ORDER MENU   \n");
  printf("\t          ==============================          \n\n");
  printf("\t\t [1] -> Dish Menu\n");
  printf("\t\t [2] -> Side Dish Menu\n");
  printf("\t\t [3] -> Drinks Menu\n");
  printf("\t\t [4] -> View Summary\n");
  printf("\t\t [5] -> MainMenu\n");
  printf("\t\t [6] -> Exit\n\n");
  printf("                  ==============================          \n");
  printf("\t           Please Enter Your Choice: ");
  scanf("%d", &menu_choice);
  system("cls");

   switch(menu_choice){

   case 1://Main Menu Choice 1
   fflush(stdin);
   printf("                  ==============================          \n");
   printf("                               KJB        \n ");
   printf("                           Restaurant        \n ");
   printf("                 ==============================          \n\n");
   printf("\t          ==============================          \n");
   printf("\t                    DISH MENU   \n");
   printf("\t          ==============================          \n\n");
   printf("\t   [0] -> Menu\n");
   int Dish_number = 1;

   //need ni siya kay kung wa mo undeclared ang dishfile
   FILE *dishfile = fopen("dish.txt", "r");
   // ga while ta kay e check una ang duha(name og price) kung equal ba sa 2
   // need kag & kung mag read kag naay int
    while (fscanf(dishfile, "%49[^0-9] %d\n", dishs[dish_count].dish_name, &dishs[dish_count].dish_price) == 2) {
      printf("\t   [%d] %-25s - Php %d\n", Dish_number, dishs[dish_count].dish_name, dishs[dish_count].dish_price);
      dish_count++;
      Dish_number++;
     }
     printf("\n");

  do{
    printf("                  ==============================          ");
    printf("\n \t            Enter your choice here : ");
    scanf("%d", &DishChoice);

        // ngari kay e check if di ba equal sa zero ang imong gi input og dili equal niya less than sa dish count
        if(DishChoice > 0 && DishChoice <= dish_count){

    printf("\t               Enter Quantity : ");
         scanf("%d", &quanDish);

         // kani ga array ta par mahibawan kung unsay gi input sa user
         purchasedItems[DishChoice] += quanDish;

    printf("\n\t           Would you like to order more?\n");
    printf("\t          Enter [1] - Yes, Enter [2] - No : ");
    scanf("%d", &again);

    }else {
        order_menu();
        return;
      }

    }while(again != 2);

   system("cls");

   break;

   case 2://Side Dish Choice 2

        fflush(stdin);
        printf("                  ==============================          \n");
        printf("                               KJB        \n ");
        printf("                           Restaurant        \n ");
        printf("                 ==============================          \n\n");
        printf("\t          ==============================          \n");
        printf("\t                  SIDE DISH MENU   \n");
        printf("\t          ==============================          \n\n");
        printf("\t   [0] -> Menu\n");;
        int Side_Dish_number = 1;

        //same japon mag declare ka pra e open si sidedish.txt
         FILE *sidedishfile = fopen("sidedish.txt", "r");
         //kani e read siya duha pero ga %49 ta  para mo read up to 49 characters niya kanag [^0-9] kay if naa siyay ma incounter nga digits ngara ra kutob nya ma store sa %s niya katong digit kay sa %d
          while (fscanf(sidedishfile, "%49[^0-9] %d\n", side_dishs[side_dish_count].Side_dish_name, &side_dishs[side_dish_count].Side_dish_price) == 2) {
                // kanag -25 kay spacing na siya bisag unsa ka taas sa name same japon spacing
               printf("\t   [%d] %-25s - Php %d\n", Side_Dish_number, side_dishs[side_dish_count].Side_dish_name, side_dishs[side_dish_count].Side_dish_price);
              side_dish_count++;
              Side_Dish_number++;
             }
         printf("\n");
          do{
               printf("                  ==============================          ");
               printf("\n \t            Enter your choice here : ");
               scanf("%d", &SideDishChoice);

                 //same japon e chck kung mo exit ba or ni lapas sa limit imong gi input
               if(SideDishChoice > 0 && SideDishChoice <= side_dish_count){

    printf("\t               Enter Quantity : ");
                scanf("%d", &quanSideDish);

                 // e total ang pila ka buok order og ang gi order
                purchasedSideItems[SideDishChoice - 1] += quanSideDish;

    printf("\n\t           Would you like to order more?\n");
    printf("\t          Enter [1] - Yes, Enter [2] - No : ");
                scanf("%d", &again);

          }else {
               order_menu();
               return;
           }

              }while(again != 2);

   system("cls");

    break;

   case 3://Main Menu Drinks Choice 3

        fflush(stdin);
        printf("                  ==============================          \n");
        printf("                               KJB        \n ");
        printf("                           Restaurant        \n ");
        printf("                 ==============================          \n\n");
        printf("\t          ==============================          \n");
        printf("\t                  DRINKS MENU   \n");
        printf("\t          ==============================          \n\n");
        printf("\t     [0] -> Menu\n");

        // soft drinks
        //read e open ang file
         FILE *softdrinksfile = fopen("softdrinks.txt", "r");

         // ang null kay kung ang pointer wala ga point sa valid na object or memory location kay ma error dayon
         if(softdrinksfile == NULL){
            printf("Error opening file for reading.\n");
            return 1;  // if failed mo return siya but e handle ang error moiiya e condition appropriately
         }
         fclose(softdrinksfile);

         // beer
         //read e open ang file
         FILE *beersfile = fopen("beers.txt", "r");

         // ang null kay kung ang pointer wala ga point sa valid na object or memory location kay ma error dayon
         if(beersfile == NULL){
            printf("Error opening file for reading.\n");
            return 1; // if failed mo return siya but e handle ang error moiiya e condition appropriately
         }
         fclose(beersfile);

         // juice
         //read e open ang file
         FILE *juicesfile = fopen("juices.txt", "r");

         // ang null kay kung ang pointer wala ga point sa valid na object or memory location kay ma error dayon
         if(juicesfile == NULL){
           printf("Error opening file for reading.\n");
           return 1; // if failed mo return siya but e handle ang error moiiya e condition appropriately
         }
         fclose(juicesfile);

       int Drink_number = 1;
       int total_drinks_count = soft_drinks_count + beer_count + juice_count;

        printf("\t                --Soft Drinks--   \n");
        for(int i = 0; i < soft_drinks_count; ++i){
            // ga declare og const(constant kanag dili na ma change ang value)
            // so ga declare ang char na e pointer ang availability which e point ang first character nga string
            // niya kanag drinks stock is grater than 0 niya ? ang ? mura na siya og if niya kung greter than gani e availabe siya kung di e not available
               const char *availability = (softsdrinks[i].soft_drinks_stocks > 0) ? "Available" : "Not Available";
               printf("\t        [%d] %s (%s) -\t PHP %d (%s)\n", Drink_number, softsdrinks[i].soft_drinks_name, softsdrinks[i].drinks_size, softsdrinks[i].soft_drinks_price, availability);
               Drink_number++;
          }

        printf("\t                  --Beer--   \n");
        for(int i = 0; i < beer_count; ++i){
                // ga declare og const(constant kanag dili na ma change ang value)
            // so ga declare ang char na e pointer ang availability which e point ang first character nga string
            // niya kanag drinks stock is grater than 0 niya ? ang ? mura na siya og if niya kung greter than gani e availabe siya kung di e not available
               const char *availabilitybeer = (beers[i].beers_stock > 0) ? "Available" : "Not Available";
               printf("\t        [%d] %s (%s) -\t PHP %d (%s)\n", Drink_number, beers[i].beers_name, beers[i].beers_size, beers[i].beers_price, availabilitybeer);
               Drink_number++;

          }

        printf("\t                  --Juice--   \n");
        for(int i = 0; i < juice_count; ++i){
                // ga declare og const(constant kanag dili na ma change ang value)
            // so ga declare ang char na e pointer ang availability which e point ang first character nga string
            // niya kanag drinks stock is grater than 0 niya ? ang ? mura na siya og if niya kung greter than gani e availabe siya kung di e not available
               const char *availabilityjuice = (juices[i].juices_stocks > 0) ? "Available" : "Not Available";
               printf("\t        [%d] %s -\t  PHP %d (%s)\n", Drink_number, juices[i].juices_name, juices[i].juices_price, availabilityjuice);
               Drink_number++;
          }
         printf("\n");

          do {
                 printf("                  ==============================          ");
                 printf("\n \t            Enter your choice here : ");
                 scanf("%d", &DrinkChoice);

                 if(DrinkChoice == 0){
                        order_menu(); //e return sa order menu
                        return;
                  }else if(DrinkChoice > 0 && DrinkChoice <= total_drinks_count){
                     int available = 0;
                     int selectedDrinkIndex = 0;

                     // chck kung available pa ang gi select nga drinks
                     // niya ari mo determine kung unsa imong gi pili
                     if(DrinkChoice <= soft_drinks_count){
                            // selection sa drinks
                            selectedDrinkIndex = DrinkChoice - 1;
                            available = softsdrinks[selectedDrinkIndex].soft_drinks_stocks;

                     }else if(DrinkChoice <= soft_drinks_count + beer_count){
                            // selection sa beer
                            // kung pila imong na select e minus og 1 tungod sa (arry[reading sa array is 0 mag una])
                            //niya ang choice e minus 1 niya sa pila kabouk soft drinks bali
                            // ex. 3 niya beer na so duha ray soft drinks e minus dayon sa drinks choice hasta minus 1 para ma reach ang beer na gi select
                             selectedDrinkIndex = DrinkChoice - 1 - soft_drinks_count;
                             available = beers[selectedDrinkIndex].beers_stock;
                     }else if(DrinkChoice <= soft_drinks_count + beer_count + juice_count){
                         // selection sa juice
                              selectedDrinkIndex = DrinkChoice - 1 - soft_drinks_count - beer_count;
                              available = juices[selectedDrinkIndex].juices_stocks;
                     }


                     // e verify kung available ba para ma promt ang user og sakto
                     if(selectedDrinkIndex != -1 && available > 0){
                            printf("\t               Enter Quantity : ");
                            scanf("%d", &quanDrinks);

                             if(DrinkChoice <= soft_drinks_count){

                             //kani mag minus na sa stocks
                             softsdrinks[selectedDrinkIndex].soft_drinks_stocks -= quanDrinks;
                             // niya e update niya para sa txt file ma minusan
                             FILE *updatedSoftDrinksFile = fopen("softdrinks.txt", "w");

                                 if (updatedSoftDrinksFile == NULL) {
                                   printf("Error opening file for writing.\n");
                                   return 1;
                                  }

                             // niya e suwat na niya ang stock na naminusan
                             for(int i = 0; i < soft_drinks_count; ++i){
                             fprintf(updatedSoftDrinksFile, "%s|%s|%d|%d\n", softsdrinks[i].soft_drinks_name, softsdrinks[i].drinks_size, softsdrinks[i].soft_drinks_price, softsdrinks[i].soft_drinks_stocks);
                             }
                             fclose(updatedSoftDrinksFile);

                     }else if(DrinkChoice <= soft_drinks_count + beer_count){

                     // mag minus nas stock
                         beers[selectedDrinkIndex].beers_stock -= quanDrinks;

                         FILE *updatebeersfile = fopen("beers.txt", "w");
                         if (beersfile == NULL) {
                             printf("Error opening file for writing.\n");
                             return 1;
                         }

                         // niya e suwat na niya ang stock na naminusan
                         for(int i = 0; i < beer_count; ++i){
                             fprintf(beersfile, "%s|%s|%d|%d\n", beers[i].beers_name, beers[i].beers_size, beers[i].beers_price, beers[i].beers_stock);
                         }

                         fclose(beersfile);

                         }else if(DrinkChoice <= soft_drinks_count + beer_count + juice_count){

                         // same japon ari
                             juices[selectedDrinkIndex].juices_stocks -= quanDrinks;
                             // e open ang file niya e suwat
                             FILE *updatejuicesfile = fopen("juices.txt", "w");

                             if(juicesfile == NULL){
                                  printf("Error opening file for writing.\n");
                                  return 1;
                             }

                             // Write the updated stock counts back to the file
                             for(int i = 0; i < juice_count; ++i){
                                  fprintf(juicesfile, "%s %d %d\n", juices[i].juices_name, juices[i].juices_price, juices[i].juices_stocks);
                              }
                              fclose(juicesfile);

                     }

                         // ngari e check kung less than ba ang available niya e notif ang user na kani ray available
                         if(quanDrinks > available){
                                printf("                  ==============================          \n");
                                printf("\t       Sorry, the quantity you entered exceeds the available stock.\n");
                                printf("\t       Available stock for this drink: %d\n", available);
                                printf("                  ==============================          \n");
                         }else{
                             // ngari e save na ang drinks na gi pili
                             purchasedDrinksItems[DrinkChoice - 1] += quanDrinks;
                             printf("\n\t           Would you like to order more?\n");
                             printf("\t          Enter [1] - Yes, Enter [2] - No : ");
                             scanf("%d", &again);
                         }
                     }else{
                         // kani kung wa na joy stock
                         printf("                  ==============================          \n");
                         printf("\t    Sorry, the selected item is currently out of stock.\n");
                         printf("                  ==============================          \n");
                     }
                  }else{
                      printf("\t       Invalid choice. Please enter a valid option.\n");
                 }
              }while(again != 2);

   system("cls");

    break;

   case 4://order summary
        fflush(stdin);// e clear niya ang output para katong bago ma display
       //calculate sa dish
        for (int i = 0; i < dish_count; ++i) {
        if (purchasedItems[i] > 0) {
            totalDish += (dishs[i].dish_price * purchasedItems[i]);
           }
        }

        //calculate sa side dish
        for (int i = 0; i < side_dish_count; ++i) {
        if (purchasedSideItems[i] > 0) {
            totalSideDish += (side_dishs[i].Side_dish_price * purchasedSideItems[i]);
           }
        }

        // Calculate total drink cost(tanan drinks)
        float totalsoftdrink = 0;

        //cal sa drinks
        for (int i = 0; i < soft_drinks_count; ++i) {
        totalsoftdrink += (softsdrinks[i].soft_drinks_price * purchasedDrinksItems[i]);
        }

        //cal sa beer
        for (int i = 0; i < beer_count; ++i) {
        totalsoftdrink += (beers[i].beers_price * purchasedDrinksItems[soft_drinks_count + i]);
        }

        //cal sa juice
        for (int i = 0; i < juice_count; ++i) {
        totalsoftdrink += (juices[i].juices_price * purchasedDrinksItems[soft_drinks_count + beer_count + i]);
        }


        totalDishOrder = totalDish;
        totalSideDishOrder = totalSideDish;
        totalDrink = totalsoftdrink;
        order.totalOrder = totalDish + totalSide + totalDrink;
        printf("                  ==============================          \n");
        printf("                               KJB        \n ");
        printf("                           Restaurant         \n ");
        printf("                 ==============================          \n\n");

       printf("\n\t\t Total: Php %.2f\n", order.totalOrder = totalDish + totalSideDish + totalsoftdrink);
       printf("                  ==============================          \n");
       printf("                  Enter name of costumer: ");
       scanf("%s", &order.name);
       printf("                  Enter Amount of money: ");
       scanf("%f", &money);
       system("cls");
       printf("                  ==============================          \n");
       printf("                               KJB        \n ");
       printf("                           Restaurant         \n ");
       printf("                 ==============================          \n\n");
       printf("\t\t\t    LOADING\n");
       printf("\t\t\t  PLEASE WAIT");
       for(int i=3; i>0; i--)
        {
            printf(".");
            Sleep(500);
        }

       system("cls");

       printf("\n");
       printf("\n");
       printf("                  ==============================          \n");
       printf("                               KJB        \n ");
       printf("                           Restaurant        \n ");
       printf("                 ==============================          \n\n");
       printf("                 ================================           \n");
       printf("\t     Cashier Name: %s\n", acc.username);
       printf("\t          ==============================          \n");
       printf("\t                      SUMMARY  \n");
       printf("\t          ==============================          \n\n");
       printf("\t     Name of customer: %s\n", order.name);
       printf("\n\t     Money: %.2f\n", money);
       printf("\t     =========================================          \n\n");
       printf("\t                    DISH ORDERED  \n");

       //pag display sa list unsay gi palit
       for (int i = 0; i < dish_count; ++i) {
        if (purchasedItems[i] > 0) {
       printf("\n\t\t %s - Php %d (Quantity: %d)", dishs[i].dish_name, dishs[i].dish_price, purchasedItems[i]);
           }
        }

       printf("\n");
       printf("\t\t\t\n               Your total Dish Ordered is Php %.2f\n", totalDish);
       printf("\t     ========================================          \n\n");
       printf("\t                 SIDE DISH ORDERED  \n");

        //pag display sa list unsay gi palit
        for (int i = 0; i < side_dish_count; ++i) {
        if (purchasedSideItems[i] > 0) {
        printf("\n\t\t %s - Php %d (Quantity: %d)", side_dishs[i].Side_dish_name, side_dishs[i].Side_dish_price, purchasedSideItems[i]);
           }
        }

       printf("\n");
       printf("\t\t\t\n             Your total Side Dish Ordered is Php %.2f\n", totalSideDish);
       printf("\t     ========================================          \n\n");
       printf("\t                   DRINKS ORDERED  \n");

        //pag display sa list unsay gi palit
        //sa drinks
       for (int i = 0; i < soft_drinks_count; ++i) {
       if (purchasedDrinksItems[i] > 0){
        printf("\n\t\t %s (%s) - Php %d (Quantity: %d)", softsdrinks[i].soft_drinks_name, softsdrinks[i].drinks_size, softsdrinks[i].soft_drinks_price, purchasedDrinksItems[i]);
         }
       }

        //pag display sa list unsay gi palit
        //sa beer
       for (int i = 0; i < beer_count; ++i) {
       if (purchasedDrinksItems[soft_drinks_count + i] > 0) {
        printf("\n\t\t %s (%s) - Php %d (Quantity: %d)", beers[i].beers_name, beers[i].beers_size, beers[i].beers_price, purchasedDrinksItems[soft_drinks_count + i]);
         }
       }

        //pag display sa list unsay gi palit
       //sa juice
       for (int i = 0; i < juice_count; ++i) {
       if (purchasedDrinksItems[soft_drinks_count + beer_count + i] > 0) {
        printf("\n\t\t %s - Php %d (Quantity: %d)", juices[i].juices_name, juices[i].juices_price, purchasedDrinksItems[soft_drinks_count + beer_count + i]);
         }
       }

       printf("\n");
       printf("\t\t\t\n              Your total Drinks Ordered is Php %.2f\n", totalDrink);
       printf("\t     ========================================          \n\n");
       printf("\t\t\t\n                       Your total  Order is\n");
       printf("\t\t\t\n                                %.2f", totalDish);
       printf("\t\t\t\n                                %.2f", totalSideDish);
       printf("\t\t\t\n                                %.2f", totalDrink);
       printf("\t\n                   --------------------------\n\n");
       printf("\t\t\t\n                            Php %.2f\n",order.totalOrder);
       printf("\n");
       printf("\t\n             ========================================          \n\n");
       printf("\n");
       printf("\t                     %.2f\n", money);
       printf("\t                     -%.2f\n", order.totalOrder);
       printf("\t            --------------------------\n\n");
       printf("\t             Change: %.2f\n\n", money - order.totalOrder);
       printf("                  ==============================          \n\n");
       time_t t;
       time(&t);
       printf("\t\t     %s", ctime(&t));
       printf("                  ==============================          \n\n");
       printf("\t\t    Process by: %s\n\n", user.acc_username);
       printf("                  ==============================          \n");
       printf("                            THANK YOU!!!        \n ");
       printf("                                &          \n ");
       printf("                           GOD BLESS!!!        \n ");
       printf("                 ==============================          \n\n");
       printf("\t\t Enter 1 to Save and Exit: ");
       scanf("%d", &exit);

       if(exit == 1){

       // ga declare e open niya e a+
        //pag display sa list unsay gi palit
            FILE *SaveOrder = fopen("purcahse_order_record.txt", "a+");

            if(SaveOrder == NULL){
                printf("File failed to open.");
                return;
            }

            //ang e same kay mao nang date, name og order
            fprintf(SaveOrder, "Process by: %s \nDate: %sName: %s Price Purchase: %.2f\n", acc.username, ctime(&t), order.name, order.totalOrder);

            fclose(SaveOrder);
         }

         else{
           printf("\nINVALID NUMBER\n");
         }
       system("cls");

    break;

   case 5:
      MainMenu();
      return;
    break;

  }

}while(menu_choice != 6);


}

void admin_menu(){

    int delete_drink_choice;
    int acc_choice, delete_choice, owner_choice, inva, add_choice, AddDishChoice;
    char stored_username[] = "user";
    char stored_password[] = "123";
    char input_password[20];
    char input_username[20];

 do{
   printf("                  ==============================          \n");
   printf("                               KJB        \n ");
   printf("                           Restaurant         \n ");
   printf("                 ==============================          \n\n");
   printf("\t          ==============================          \n");
   printf("\t                   ADMIN LOGIN    \n");
   printf("\t          ==============================          \n\n");
   printf("\t           Enter Username: ");
   scanf("%s", &input_username);
   printf("\t           Enter Password: ");
   scanf("%s", &input_password);
   system("cls");

   //strcmp string compare gi compare niya ang imong gi input og ang save na account
   if(strcmp(input_username, stored_username) == 0 && strcmp(input_password, stored_password) == 0){

         owner_menu();
         return;

         }
         else{
            printf("\n\t Invalid Username or password\n");
            }

  }while(input_username != stored_username || input_password != stored_password);
}

void owner_menu(){

    int owner_choice;

             system("cls");
             printf("                  ==============================          \n");
             printf("                               KJB        \n ");
             printf("                           Restaurant         \n ");
             printf("                 ==============================          \n\n");
             printf("\t          ==============================          \n");
             printf("\t                  OWNER MENU   \n");
             printf("\t          ==============================          \n\n");
             printf("\t\t [1] -> View Sales\n");
             printf("\t\t [2] -> Add Product\n");
             printf("\t\t [3] -> Delete Product\n");
             printf("\t\t [4] -> Add Account\n");
             printf("\t\t [5] -> Date Product Added/Deleted\n");
             printf("\t\t [6] -> Modify Product Price\n");
             printf("\t\t [7] -> Back To Main Menu\n");
             printf("\t\t [8] -> Exit\n\n");
             printf("                  ==============================          \n");
             printf("\t           Please Enter Your Choice: ");
             scanf("%d", &owner_choice);
             system("cls");

              switch(owner_choice){

              case 1://Owner menu choice 1
                   view_sales();
                   return;
                   break;

              case 2://Owner menu choice 2
                   owner_add_product();
                   return;
                   break;

              case 3://Owner menu choice 3
                   owner_delete_product();
                   return;
                   break;

              case 4://Owner menu choice 4
                   add_account();
                   return;
                   break;

              case 5:
                   date_product();
                   return;
                   break;

              case 6:
                  modify_price_menu();
                  return;
                  break;

              case 7:
                  MainMenu();
                  return;
                break;

                }while(owner_choice != 8);//add menu

}

void add_account(){

     int userCount = 0;

     system("cls");
     printf("                  ==============================          \n");
     printf("                               KJB        \n ");
     printf("                           Restaurant         \n ");
     printf("                 ==============================          \n\n");
     printf("\t          ==============================          \n");
     printf("\t                  REGISTER MENU   \n");
     printf("\t          ==============================          \n\n");

     // file open niya, a for append mode e open niya niya maka suwat ka without overwiteing the file
     FILE *accountfile = fopen("accountUsers.txt", "a");

     printf("\t           Enter Username: ");
     scanf("%s", &user.acc_username);

     // file open niya for read mode only
     FILE *checkaccountfile = fopen("accountUsers.txt", "r");

     // file scanf e read every line hangtod sa end of file(EOF)
     while(fscanf(checkaccountfile, "%s %s", tempUser.acc_username, tempUser.acc_password) != EOF){
            // e compare dayon if naa na ba or wa pa
        if(strcmp(user.acc_username, tempUser.acc_username) == 0){
            fclose(checkaccountfile);
            fclose(accountfile);
            printf("                  ==============================          \n");
            printf("                               KJB        \n ");
            printf("                           Restaurant         \n ");
            printf("                 ==============================          \n\n");
            printf("\n\n\t      Username already taken. Please choose a different username.\n");
            return;
        }
     }

    fclose(checkaccountfile);

    checkaccountfile = fopen("users.txt", "r");
    while (fscanf(checkaccountfile, "%s %s",  tempUser.acc_username, tempUser.acc_password) != EOF) {
        userCount++;
    }

    fclose(checkaccountfile);

    if(userCount >= MAX_USER_ACCOUNT){
        fclose(accountfile);
       printf("                  ==============================          \n");
       printf("                               KJB        \n ");
       printf("                           Restaurant         \n ");
       printf("                 ==============================          \n\n");
        printf("\n\n\t        Account limit reached. Cannot register more users.\n");
        return;
    }

     printf("\t           Enter Password: ");
     scanf("%s", &user.acc_password);

     fprintf(accountfile, "%s %s\n", user.acc_username, user.acc_password);

     fclose(accountfile);
     printf("\n\n\t         Registration successful!\n");
     printf("\n\t\t LOADING");
        for (int i = 3; i > 0; i--) {
            printf(".");
            Sleep(500);
        }
        owner_menu();
        system("cls");

}

void owner_add_product(){

    system("cls");
    int add_drink_choice, add_choice;

                 do{
                   printf("                  ==============================          \n");
                   printf("                               KJB        \n ");
                   printf("                           Restaurant         \n ");
                   printf("                 ==============================          \n\n");
                   printf("\t          ==============================          \n");
                   printf("\t                  ADD MENU   \n");
                   printf("\t          ==============================          \n\n");
                   printf("\t\t [1] -> Add Dish Menu\n");
                   printf("\t\t [2] -> Add Side Dish Menu\n");
                   printf("\t\t [3] -> Add Drinks Menu\n");
                   printf("\t\t [4] -> Owner Menu\n");
                   printf("\t\t [5] -> Exit\n\n");
                   printf("                  ==============================          \n");
                   printf("\t           Please Enter Your Choice: ");
                   scanf("%d", &add_choice);
                   system("cls");

                   switch(add_choice){
                       case 1:
                          add_dish_data();
                          return;
                          break;

                       case 2:
                          add_side_dish_data();
                          return;
                          break;

                       case 3:

                                if (soft_drinks_count >= MAX_SOFT_DRINKS){
                                printf("\n\t Cannot add more. max capacity");
                                break;
                                }
                                do{
                                clearBuffer();
                                printf("\t          ==============================          \n");
                                printf("\t                  ADD DRINK MENU   \n");
                                printf("\t          ==============================          \n\n");
                                printf("\t\t [1] -> Soft Drinks\n");
                                printf("\t\t [2] -> Beer\n");
                                printf("\t\t [3] -> Juice\n");
                                printf("\t\t [4] -> Owner Menu\n");
                                printf("\t\t [5] -> Exit\n\n");
                                printf("                  ==============================          \n");
                                printf("\t           Please Enter Your Choice: ");
                                scanf("%d", &add_drink_choice);
                                system("cls");

                                switch(add_drink_choice){

                                case 1:
                                    add_soft_drinks_data();
                                    return;
                                    break;

                                case 2:
                                    add_beer_data();
                                    return;
                                    break;

                                case 3:
                                    add_juice_data();
                                    return;
                                    break;
                                case 4:
                                    owner_menu();
                                    return;
                                    break;
                                }
                                }while(add_drink_choice != 5);

                case 4:
                    owner_menu();
                    return;
                    break;
                    }

  }while(add_choice != 5);
}
void add_dish_data(){

                          do{

                                if (dish_count >= MAX_DISH){
                                printf("\n\t Cannot add more. max capacity");
                                break;
                                }

                                time_t t;
                                time(&t);

                                clearBuffer();
                                printf("\t          ==============================          \n");
                                printf("\t                  ADD DISH MENU   \n");
                                printf("\t          ==============================          \n\n");

                                printf("\n\t Enter Product Name: ");
                                fgets(dishs[dish_count].dish_name, sizeof(dishs[dish_count].dish_name), stdin);
                                dishs[dish_count].dish_name[strcspn(dishs[dish_count].dish_name, "\n")] = '\0';

                                int isDuplicate = 0;
                                for (int i = 0; i < dish_count; ++i) {
                                if (strcmp(dishs[i].dish_name, dishs[dish_count].dish_name) == 0) {
                                isDuplicate = 1;

                                printf("\t ========================================          ");
                                printf("\n\t This dish already exists in the menu.\n");
                                printf("\t ========================================          \n");
                                    break;
                                   }
                                }

                                if (isDuplicate) {
                                 continue; // if duplicate e skip ang tanang loop niya continue
                                }

                                printf("\n\t Enter Product Price: ");
                                scanf("%d", &dishs[dish_count].dish_price);

                                printf("\n\t Product added: %s - Php %d\n", dishs[dish_count].dish_name, dishs[dish_count].dish_price);

                                FILE *savedatedish = fopen("dish_add_record.txt", "a+");
                                if(savedatedish == NULL){
                                   printf("File failed to open.");
                                   return;
                                }

                                fprintf(savedatedish, "Date: %sName: %s \n", ctime(&t), dishs[dish_count].dish_name);
                                fclose(savedatedish);

                                //para mahibawan nga na sud nas limit imong mga dish
                                dish_count++;
                                //para ma save siya sa text file(kumbaga na sudlan na data imong text file)
                                save_dish();

                                 printf("\n\t Do you want to add more dishes? (1 for Yes / 0 for No): ");
                                 int addMore;
                                 scanf("%d", &addMore);

                                   if (addMore == 1) {
                                        continue;

                                   }else{
                                       owner_add_product();
                                       system("cls");
                                       return;
                                    }
                                   system("cls");
                              }while(1);
                           system("cls");
}
void add_side_dish_data(){

     do{
                                if (side_dish_count >= MAX_SIDE_DISH){
                                printf("\n\t Cannot add more. max capacity");
                                break;
                                }

                                time_t t;
                                time(&t);

                                clearBuffer();
                                printf("\t          ==============================          \n");
                                printf("\t                  ADD SIDE DISH MENU   \n");
                                printf("\t          ==============================          \n\n");

                                printf("\n\t Enter Product Name: ");
                                fgets(side_dishs[side_dish_count].Side_dish_name, sizeof(side_dishs[side_dish_count].Side_dish_name), stdin);
                                side_dishs[side_dish_count].Side_dish_name[strcspn(side_dishs[side_dish_count].Side_dish_name, "\n")] = '\0';

                                // Check if the side dish already exists
                                int isDuplicateSideDish = 0;
                                for(int i = 0; i < side_dish_count; ++i){
                                if(strcmp(side_dishs[i].Side_dish_name, side_dishs[side_dish_count].Side_dish_name) == 0){
                                   isDuplicateSideDish = 1;
                                   printf("\t ========================================          ");
                                   printf("\n\t This side dish already exists in the menu.\n");
                                   printf("\t ========================================          \n");
                                   break;
                                    }
                                  }

                                if (isDuplicateSideDish){
                                continue;
                                }

                                printf("\n\t Enter Product Price: ");
                                scanf("%d", &side_dishs[side_dish_count].Side_dish_price);

                                printf("\n\t Product added: %s - Php %d\n", side_dishs[side_dish_count].Side_dish_name, side_dishs[side_dish_count].Side_dish_price);

                                FILE *savedatesidedish = fopen("side_dish_add_record.txt", "a+");
                                if(savedatesidedish == NULL){
                                   printf("File failed to open.");
                                   return;
                                }

                                fprintf(savedatesidedish, "Date: %sName: %s \n", ctime(&t), side_dishs[side_dish_count].Side_dish_name);
                                fclose(savedatesidedish);

                                side_dish_count++;
                                save_side_dish();

                                 printf("\n\t Do you want to add more dishes? (1 for Yes / 0 for No): ");
                                 int addMore;
                                 scanf("%d", &addMore);

                                   if (addMore == 1) {
                                        continue;}
                                   if(addMore == 0){
                                       owner_add_product();
                                       system("cls");
                                       return;
                                    }
                              }while(1);
                               system("cls");
}
void add_soft_drinks_data(){

    do{
                                time_t t;
                                time(&t);

                                clearBuffer();
                                printf("\t          ==============================          \n");
                                printf("\t                  ADD SOFT DRINKS MENU   \n");
                                printf("\t          ==============================          \n\n");

                                printf("\n\t Enter Product Name: ");
                                fgets(softsdrinks[soft_drinks_count].soft_drinks_name, sizeof(softsdrinks[soft_drinks_count].soft_drinks_name), stdin);
                                softsdrinks[soft_drinks_count].soft_drinks_name[strcspn(softsdrinks[soft_drinks_count].soft_drinks_name, "\n")] = '\0';

                                int isDuplicateSoftDrink = 0;
                                for(int i = 0; i < soft_drinks_count; ++i){
                                if(strcmp(softsdrinks[i].soft_drinks_name, softsdrinks[soft_drinks_count].soft_drinks_name) == 0){
                                    isDuplicateSoftDrink = 1;
                                    printf("\t ========================================          ");
                                    printf("\n\t This soft drink already exists in the menu.\n");
                                    printf("\t ========================================          \n");
                                    break;
                                     }
                                }

                                if(isDuplicateSoftDrink){
                                        continue;
                                }

                                printf("\t Enter product size: ");
                                fgets(softsdrinks[soft_drinks_count].drinks_size, sizeof(softsdrinks[soft_drinks_count].drinks_size), stdin);
                                softsdrinks[soft_drinks_count].drinks_size[strcspn(softsdrinks[soft_drinks_count].drinks_size, "\n")] = '\0';

                                printf("\n\t Enter Product Price: ");
                                scanf("%d", &softsdrinks[soft_drinks_count].soft_drinks_price);

                                printf("\n\t Enter Product stocks: ");
                                scanf("%d", &softsdrinks[soft_drinks_count].soft_drinks_stocks);

                                printf("\n\t Product added: %s %s - Php %d (%d)\n", softsdrinks[soft_drinks_count].soft_drinks_name, softsdrinks[soft_drinks_count].drinks_size, softsdrinks[soft_drinks_count].soft_drinks_price, softsdrinks[soft_drinks_count].soft_drinks_stocks);

                                FILE *savedatesoftdrink = fopen("drinks_add_record.txt", "a+");
                                if(savedatesoftdrink == NULL){
                                   printf("File failed to open.");
                                   return;
                                }

                                fprintf(savedatesoftdrink, "Date: %sName: %s (%s)\n", ctime(&t), softsdrinks[soft_drinks_count].soft_drinks_name, softsdrinks[soft_drinks_count].drinks_size);
                                fclose(savedatesoftdrink);

                                soft_drinks_count++;
                                save_soft_drinks();

                                 printf("\n\t Do you want to add more dishes? (1 for Yes / 0 for No): ");
                                 int addMore;
                                 scanf("%d", &addMore);

                                   if (addMore == 1) {
                                        continue;

                                   }else{
                                       owner_add_product();
                                       system("cls");
                                       return;
                                    }
                                   system("cls");
                                      }while(1);
                                       system("cls");
}
void add_beer_data(){
    do{
                                time_t t;
                                time(&t);

                                clearBuffer();
                                printf("\t          ==============================          \n");
                                printf("\t                  ADD BEER MENU   \n");
                                printf("\t          ==============================          \n\n");

                                printf("\n\t Enter Product Name: ");
                                fgets(beers[beer_count].beers_name, sizeof(beers[beer_count].beers_name), stdin);
                                beers[beer_count].beers_name[strcspn(beers[beer_count].beers_name, "\n")] = '\0';

                                int isDuplicateBeer = 0;
                                for(int i = 0; i < beer_count; ++i){
                                if(strcmp(beers[i].beers_name, beers[beer_count].beers_name) == 0){
                                isDuplicateBeer = 1;
                                     printf("\t ========================================          ");
                                     printf("\n\t This beer already exists in the menu.\n");
                                     printf("\t ========================================          \n");
                                     break;
                                      }
                                }

                                if(isDuplicateBeer){
                                 continue;
                                }

                                printf("\t Enter product size: ");
                                fgets(beers[beer_count].beers_size, sizeof(beers[beer_count].beers_size), stdin);
                                beers[beer_count].beers_size[strcspn(beers[beer_count].beers_size, "\n")] = '\0';

                                printf("\n\t Enter Product Price: ");
                                scanf("%d", &beers[beer_count].beers_price);

                                printf("\n\t Enter Product stocks: ");
                                scanf("%d", &beers[beer_count].beers_stock);

                                printf("\n\t Product added: %s %s - Php %d (%d)\n", beers[beer_count].beers_name, beers[beer_count].beers_size, beers[beer_count].beers_price, beers[beer_count].beers_stock);

                                FILE *savedatebeer = fopen("beer_add_record.txt", "a+");
                                if(savedatebeer == NULL){
                                   printf("File failed to open.");
                                   return;
                                }

                                fprintf(savedatebeer, "Date: %sName: %s (%s)\n", ctime(&t), beers[beer_count].beers_name, beers[beer_count].beers_size);
                                fclose(savedatebeer);

                                beer_count++;
                                save_beer();

                                 printf("\n\t Do you want to add more dishes? (1 for Yes / 0 for No): ");
                                 int addMore;
                                 scanf("%d", &addMore);

                                   if (addMore == 1) {
                                        continue;

                                   }else{
                                       owner_add_product();
                                       system("cls");
                                       return;
                                    }
                                       system("cls");
                                      }while(1);
                                       system("cls");
}

void add_juice_data(){
     do{
                           if(juice_count >= MAX_JUICE){
                                printf("\n\t Cannot add more. max capacity");
                                break;
                                }

                                time_t t;
                                time(&t);

                                clearBuffer();
                                printf("\t          ==============================          \n");
                                printf("\t                  ADD JUICE MENU   \n");
                                printf("\t          ==============================          \n\n");

                                printf("\n\t Enter Product Name: ");
                                fgets(juices[juice_count].juices_name, sizeof(juices[juice_count].juices_name), stdin);
                                juices[juice_count].juices_name[strcspn(juices[juice_count].juices_name, "\n")] = '\0';

                                int isDuplicateJuice = 0;
                                for(int i = 0; i < juice_count; ++i){
                                if(strcmp(juices[i].juices_name, juices[juice_count].juices_name) == 0){
                                   isDuplicateJuice = 1;
                                   printf("\t ========================================          ");
                                   printf("\n\t This juice already exists in the menu.\n");
                                   printf("\t ========================================          \n");
                                   break;
                                     }
                                }

                                if(isDuplicateJuice){
                                continue;
                                }

                                printf("\n\t Enter Product Price: ");
                                scanf("%d", &juices[juice_count].juices_price);

                                printf("\n\t Enter Product stocks: ");
                                scanf("%d", &juices[juice_count].juices_stocks);

                                printf("\n\t Product added: %s - Php %d (%d)\n", juices[juice_count].juices_name, juices[juice_count].juices_price, juices[juice_count].juices_stocks);

                                FILE *savedatejuice = fopen("juice_add_record.txt", "a+");
                                if(savedatejuice == NULL){
                                   printf("File failed to open.");
                                   return;
                                }

                                fprintf(savedatejuice, "Date: %sName: %s \n", ctime(&t), juices[juice_count].juices_name);
                                fclose(savedatejuice);

                                juice_count++;
                                save_juice();

                                 printf("\n\t Do you want to add more dishes? (1 for Yes / 0 for No): ");
                                 int addMore;
                                 scanf("%d", &addMore);

                                   if (addMore == 1) {
                                        continue;

                                   }else{
                                       owner_add_product();

                                       return;
                                    }
                               system("cls");
                              }while(1);

                              system("cls");
}
void owner_delete_product(){

     int delete_choice, delete_drink_choice;

    do{
            system("cls");
            printf("                  ==============================          \n");
            printf("                               KJB        \n ");
            printf("                           Restaurant         \n ");
            printf("                 ==============================          \n\n");
            printf("\t          ==============================          \n");
            printf("\t                   DELETE MENU   \n");
            printf("\t          ==============================          \n\n");
            printf("\t\t [1] -> Delete Dish Menu\n");
            printf("\t\t [2] -> Delete Side Dish Menu\n");
            printf("\t\t [3] -> Delete Drinks Menu\n");
            printf("\t\t [4] -> Owner Menu\n");
            printf("\t\t [5] -> Exit\n\n");
            printf("                  ==============================          \n");
            printf("\t           Please Enter Your Choice: ");
            scanf("%d", &delete_choice);
            system("cls");

            switch(delete_choice){
            case 1:
                delete_dish_data();
                return;
                break;

            case 2:
                delete_side_dish_data();
                return;
                break;

            case 3:

                do{
                 system("cls");
                 printf("\t          ==============================          \n");
                 printf("\t                  DELETE DRINKS MENU   \n");
                 printf("\t          ==============================          \n\n");
                 printf("\t\t [1] -> Soft Drinks\n");
                 printf("\t\t [2] -> Beer\n");
                 printf("\t\t [3] -> Juice\n");
                 printf("\t\t [4] -> Delete Menu\n");
                 printf("\t\t [5] -> Exit\n\n");
                 printf("                  ==============================          \n");
                 printf("\t           Please Enter Your Choice: ");
                 scanf("%d", &delete_drink_choice);

                 system("cls");

                 switch(delete_drink_choice){

                 case 1:
                     delete_soft_drinks_data();
                     return;
                    break;

                 case 2:
                     delete_beer_data();
                     return;
                    break;

                 case 3:
                     delete_juice_data();
                     return;
                    break;

                 case 4:
                     owner_delete_product();
                     return;
                    break;

                 }

             }while(delete_drink_choice != 5);//delete drinks

                break;

            case 4:
                owner_menu();
                return;
                break;

            }

    }while(delete_choice != 5);//delete menu

}

void delete_dish_data(){

    int del_dish;

    time_t t;
    time(&t);

    printf("                  ==============================          \n");
    printf("                               KJB        \n ");
    printf("                           Restaurant        \n ");
    printf("                 ==============================          \n\n");
    printf("\t          ==============================          \n");
    printf("\t                 DELETE DISH MENU   \n");
    printf("\t          ==============================          \n\n");
    printf("\t   [0] -> Delete Menu\n");
    int Dish_number = 1;

    FILE *dishfile = fopen("dish.txt", "r");
    while (fscanf(dishfile, "%49[^0-9] %d\n", dishs[dish_count].dish_name, &dishs[dish_count].dish_price) == 2) {
        printf("\t   [%d] %-25s - Php %d\n", Dish_number, dishs[dish_count].dish_name, dishs[dish_count].dish_price);
        dish_count++;
        Dish_number++;
    }
    printf("\n");
    fclose(dishfile);

    printf("\t          ==============================          \n");
    printf("\t           Please Enter Your Choice: ");
    scanf("%d", &del_dish);

    if (del_dish == 0) {

    } else if (del_dish >= 1 && del_dish <= dish_count) {

        FILE *tempdish = fopen("tempdish.txt", "w");
        dishfile = fopen("dish.txt", "r");

        int currentDish = 1;
        while (fscanf(dishfile, "%49[^0-9] %d\n", dishs[dish_count].dish_name, &dishs[dish_count].dish_price) == 2) {
            if (currentDish != del_dish) {
                fprintf(tempdish, "%s %d\n", dishs[dish_count].dish_name, dishs[dish_count].dish_price);
            }
            currentDish++;
        }

        fclose(dishfile);
        fclose(tempdish);

        remove("dish.txt");
        rename("tempdish.txt", "dish.txt");

        FILE *savedeldish = fopen("dish_delete_record.txt", "a+");
        if (savedeldish == NULL) {
            printf("Error opening log file.\n");
            return;
        }

        fprintf(savedeldish, "Date: %sName: %s \n", ctime(&t), dishs[del_dish - 1].dish_name);
        fclose(savedeldish);

        printf("\n\t\t DELETING");
        for(int i=3; i>0; i--)
        {
            printf(".");
            Sleep(500);
        }
        printf("\n\t\t Dish deleted successfully!\n");
    } else {
        printf("\n\t\t Invalid choice. Please enter a valid option.\n");
    }
     printf("\n\t\t LOADING");
     for(int i=3; i>0; i--)
        {
            printf(".");
            Sleep(500);
        }
    system("cls");

    owner_delete_product();

}

void delete_side_dish_data(){

      int del_side;

           time_t t;
           time(&t);

           printf("                  ==============================          \n");
           printf("                               KJB        \n ");
           printf("                           Restaurant        \n ");
           printf("                 ==============================          \n\n");
           printf("\t          ==============================          \n");
           printf("\t               DELETE SIDE DISH MENU   \n");
           printf("\t          ==============================          \n\n");
           printf("\t   [0] -> Delete Menu\n");
           int Side_Dish_number = 1;

           FILE *sidedishfile = fopen("sidedish.txt", "r");
               while (fscanf(sidedishfile, "%49[^0-9] %d\n", side_dishs[side_dish_count].Side_dish_name, &side_dishs[side_dish_count].Side_dish_price) == 2) {
               printf("\t   [%d] %s - Php %d\n", Side_Dish_number, side_dishs[side_dish_count].Side_dish_name, side_dishs[side_dish_count].Side_dish_price);
               side_dish_count++;
               Side_Dish_number++;
               }
               printf("\n");
               fclose(sidedishfile);
               printf("\t          ==============================          \n");
               printf("\t           Please Enter Your Choice: ");
               scanf("%d", &del_side);


               if (del_side == 0) {

    }else if (del_side >= 1 && del_side <= side_dish_count){

        FILE *tempside = fopen("tempside.txt", "w");
        sidedishfile = fopen("sidedish.txt", "r");

        int currentSide = 1;
        int index = 0;

        while (fscanf(sidedishfile, "%49[^0-9] %d\n", side_dishs[index].Side_dish_name, &side_dishs[index].Side_dish_price) == 2) {
        if (currentSide != del_side) {
        fprintf(tempside, "%s %d\n", side_dishs[index].Side_dish_name, side_dishs[index].Side_dish_price);
        }
        currentSide++;
        index++;
        }

        fclose(sidedishfile);
        fclose(tempside);

        remove("sidedish.txt");
        rename("tempside.txt", "sidedish.txt");

        FILE *savedelsidedish = fopen("side_dish_delete_record.txt", "a+");
        if(savedelsidedish == NULL) {
            printf("Error opening log file.\n");
            return;
        }

        fprintf(savedelsidedish, "Date: %sName: %s \n", ctime(&t), side_dishs[del_side - 1].Side_dish_name);
        fclose(savedelsidedish);


        printf("\n\t\t DELETING");
        for(int i=3; i>0; i--)
        {
            printf(".");
            Sleep(500);
        }
        printf("\n\t\t Side Dish deleted successfully!\n");
    } else {
        printf("\n\t\t Invalid choice. Please enter a valid option.\n");
    }
    printf("\n\t\t LOADING");
     for(int i=3; i>0; i--)
        {
            printf(".");
            Sleep(500);
        }
    system("cls");

     owner_delete_product();

}

void delete_soft_drinks_data(){

    FILE *softdrinksfile = fopen("softdrinks.txt", "r");
    FILE *tempsoftdrinksfile = fopen("tempsoftdrinks.txt", "w");

    if(softdrinksfile == NULL || tempsoftdrinksfile == NULL){
        printf("Error opening file for writing.\n");
        return 1;
    }

    int soft_drinks_number = 1, del_soft;
    int productdeleteitem[MAX_SOFT_DRINKS] = {0};

      time_t t;
      time(&t);

      printf("\t          ==============================          \n");
      printf("\t                  DELETE SOFT DRINKS MENU   \n");
      printf("\t          ==============================          \n\n");
      printf("\t   [0] -> Delete Menu\n");
     for(int i = 0; i < soft_drinks_count; ++i){
               printf("\t   [%d] %s (%s) \t\t- PHP %d (%d)\n", soft_drinks_number, softsdrinks[i].soft_drinks_name, softsdrinks[i].drinks_size, softsdrinks[i].soft_drinks_price, softsdrinks[i].soft_drinks_stocks);
               soft_drinks_number++;
          }
      printf("\n");
      printf("\t          ==============================          \n\n");
      printf("\t           Please Enter Your Choice: ");
      scanf("%d", &del_soft);

            productdeleteitem[del_soft - 1] = 1;
            int newsoftdrinksCount = 0;

    for (int i = 0; i < soft_drinks_count; ++i){
    if (!productdeleteitem[i]){
        fscanf(softdrinksfile, "%49[^|]|%19[^|]|%d|%d\n", softsdrinks[newsoftdrinksCount].soft_drinks_name, softsdrinks[newsoftdrinksCount].drinks_size, &softsdrinks[newsoftdrinksCount].soft_drinks_price, &softsdrinks[newsoftdrinksCount].soft_drinks_stocks);
        fprintf(tempsoftdrinksfile, "%s|%s|%d|%d\n", softsdrinks[newsoftdrinksCount].soft_drinks_name, softsdrinks[newsoftdrinksCount].drinks_size, softsdrinks[newsoftdrinksCount].soft_drinks_price, softsdrinks[newsoftdrinksCount].soft_drinks_stocks);
        newsoftdrinksCount++;

        printf("\n\t\t DELETING");
        for(int i=3; i>0; i--)
        {
            printf(".");
            Sleep(500);
        }
     printf("\n\t\t Soft Drink deleted successfully!\n");

     printf("\n\t\t LOADING");
     for(int i=3; i>0; i--)
        {
            printf(".");
            Sleep(500);
        }
    system("cls");

    } else {
        char buffer[100];
        fgets(buffer, sizeof(buffer), softdrinksfile);
    }
}

    soft_drinks_count = newsoftdrinksCount;

    fclose(softdrinksfile);
    fclose(tempsoftdrinksfile);

    remove("softdrinks.txt");
    rename("tempsoftdrinks.txt", "softdrinks.txt");

    FILE *savedelsoftdrinks = fopen("softdrinks_delete_record.txt", "a+");
        if(savedelsoftdrinks == NULL) {
            printf("Error opening log file.\n");
            return;
        }

        fprintf(savedelsoftdrinks, "Date: %sName: %s \n", ctime(&t), softsdrinks[del_soft - 1].soft_drinks_name);
        fclose(savedelsoftdrinks);

    if(del_soft == 0){
     printf("\n\t\t LOADING");
     for(int i=3; i>0; i--)
        {
            printf(".");
            Sleep(500);
        }
    system("cls");
    }

   owner_delete_product();
}

void delete_beer_data(){

    FILE *beersfile = fopen("beers.txt", "r");
    FILE *tempbeersfile = fopen("tempbeers.txt", "w");

    if(beersfile == NULL || tempbeersfile == NULL){
        printf("Error opening file for writing.\n");
        return;
    }

    int beer_number = 1, del_beer;

    time_t t;
    time(&t);

    printf("\t          ==============================          \n");
    printf("\t                  DELETE BEER MENU   \n");
    printf("\t          ==============================          \n\n");
    printf("\t   [0] -> Delete Menu\n");

    for (int i = 0; i < beer_count; ++i) {
        printf("\t   [%d] %s (%s) \t\t- PHP %d (%d)\n", beer_number, beers[i].beers_name, beers[i].beers_size, beers[i].beers_price, beers[i].beers_stock);
        beer_number++;
    }

    printf("\n");
    printf("\t          ==============================          \n\n");
    printf("\t           Please Enter Your Choice: ");
    scanf("%d", &del_beer);

    for (int i = 0; i < beer_count; ++i) {
        if (i + 1 != del_beer) {
            fprintf(tempbeersfile, "%s|%s|%d|%d\n", beers[i].beers_name, beers[i].beers_size, beers[i].beers_price, beers[i].beers_stock);
        }
    }
    fclose(beersfile);
    fclose(tempbeersfile);

    remove("beers.txt");
    rename("tempbeers.txt", "beers.txt");

    FILE *savedelbeers = fopen("beers_delete_record.txt", "a+");
        if(savedelbeers == NULL) {
            printf("Error opening log file.\n");
            return;
        }

        fprintf(savedelbeers, "Date: %sName: %s \n", ctime(&t), beers[del_beer - 1].beers_name);
        fclose(savedelbeers);

    if(del_beer == 0){
        printf("\n\t\t LOADING");
        for(int i=3; i>0; i--)
        {
            printf(".");
            Sleep(500);
        }
        system("cls");
    }


}

void delete_juice_data(){


    FILE *juicesfile = fopen("juices.txt", "r");
    FILE *tempjuicesfile = fopen("tempjuices.txt", "w");

    if (juicesfile == NULL || tempjuicesfile == NULL) {
        printf("Error opening file for writing.\n");
        return;
    }

    int juice_number = 1, del_juice;
    int productdeleteitem[MAX_JUICE] = {0};

    time_t t;
    time(&t);
    printf("\t          ==============================          \n");
    printf("\t                  DELETE JUICE MENU   \n");
    printf("\t          ==============================          \n\n");
    printf("\t   [0] -> Delete Menu\n");

     for(int i = 0; i < juice_count; ++i){
      printf("\t   [%d] %s \t\t- PHP %d\n", juice_number, juices[i].juices_name, juices[i].juices_price, juices[i].juices_stocks);
        juice_number++;
        }

    printf("\n");
    printf("\t          ==============================          \n\n");
    printf("\t           Please Enter Your Choice: ");
    scanf("%d", &del_juice);

    productdeleteitem[del_juice - 1] = 1;

    int newJuiceCount = 0;

    for (int i = 0; i < juice_count; ++i) {
        if (!productdeleteitem[i]) {
            fscanf(juicesfile, "%s %d\n", juices[newJuiceCount].juices_name, &juices[newJuiceCount].juices_price, &juices[newJuiceCount].juices_stocks);
            fprintf(tempjuicesfile, "%s %d\n", juices[newJuiceCount].juices_name, juices[newJuiceCount].juices_price, juices[newJuiceCount].juices_stocks);
            newJuiceCount++;

            printf("\n\t\t DELETING");
            for (int i = 3; i > 0; i--) {
                printf(".");
                Sleep(500);
            }
            printf("\n\t\t Juice deleted successfully!\n");

            printf("\n\t\t LOADING");
            for (int i = 3; i > 0; i--) {
                printf(".");
                Sleep(500);
            }
            system("cls");
        } else {
            char buffer[100];
            fgets(buffer, sizeof(buffer), juicesfile);
        }
    }

    juice_count = newJuiceCount;

    fclose(juicesfile);
    fclose(tempjuicesfile);

    remove("juices.txt");
    rename("tempjuices.txt", "juices.txt");

     FILE *savedeljuices = fopen("juices_delete_record.txt", "a+");
        if(savedeljuices == NULL) {
            printf("Error opening log file.\n");
            return;
        }

        fprintf(savedeljuices, "Date: %sName: %s \n", ctime(&t), juices[del_juice - 1].juices_name);
        fclose(savedeljuices);

    if (del_juice == 0) {
        printf("\n\t\t LOADING");
        for (int i = 3; i > 0; i--) {
            printf(".");
            Sleep(500);
        }
        system("cls");
    }

    owner_delete_product();
}

void view_sales() {
                   char line[100];
                   float totalPurchase = 0.0;

                   printf("                  ==============================          \n");
                   printf("                               KJB        \n ");
                   printf("                            Restaurant         \n ");
                   printf("                 ==============================          \n\n");
                   printf("                  ==============================          \n");
                   printf("                           TOTAL SALES       \n ");
                   printf("                 ==============================          \n\n");


                   FILE *SaveOrder = fopen("purcahse_order_record.txt", "r");

                   if(SaveOrder == NULL){
                    printf("purcahse_order_record file failed to open.");
                    return;
                    }
                  printf("                 ==============================          \n");
                  while (fgets(line, sizeof(line), SaveOrder) != NULL) {
                   printf("\t   %s", line);

                 char *priceString = strstr(line, "Price Purchase:");
                  if (priceString != NULL){
                  float price;
                    sscanf(priceString, "Price Purchase: %f", &price);
                    totalPurchase += price;
                     }
                  }
                  printf("                 ==============================          \n");
                  fclose(SaveOrder);
                  printf("                 Total Earn: Php:%.2f\n", totalPurchase);
                  printf("                 ==============================          \n\n");
                  printf("\t    Press 'Enter' to Accounts Menu...\n\n\n");
                  getch();
                  system("cls");
                  owner_menu();
}

void date_product(){

            char line[100];

             printf("\t          ==============================          \n");
             printf("\t             ADD/DELETE PRODUCT MENU   \n");
             printf("\t          ==============================          \n\n");

             printf("\t          ==============================          \n");
             printf("\t                      DISH   \n");
             printf("\t          ==============================          \n");
             printf("\t          ==============================          \n");
             printf("\t                   DISH ADDED   \n");
             printf("\t          ==============================          \n");

                   FILE *savedatedish = fopen("dish_add_record.txt", "r");

                   if(savedatedish == NULL){
                      printf("file failed to open.");
                      return;
                    }
                  printf("\n");
                  while (fgets(line, sizeof(line), savedatedish) != NULL){
                      printf("\t   %s", line);
                  }
                  fclose(savedatedish);

             printf("\t          ==============================          \n");
             printf("\t                  DISH DELETED   \n");
             printf("\t          ==============================          \n");

             FILE *savedeldish = fopen("dish_delete_record.txt", "a+");
             if (savedeldish == NULL){
                   printf("Error opening log file.\n");
                   return;
             }

             printf("\n");
             while (fgets(line, sizeof(line), savedatedish) != NULL){
                      printf("\t   %s", line);
             }
             fclose(savedeldish);

             printf("\t          ==============================          \n");
             printf("\t                     SIDE DISH   \n");
             printf("\t          ==============================          \n");
             printf("\t          ==============================          \n");
             printf("\t                 SIDE DISH ADDED   \n");
             printf("\t          ==============================          \n");

             FILE *savedatesidedish = fopen("side_dish_add_record.txt", "a+");
             if(savedatesidedish == NULL){
                        printf("File failed to open.");
                        return;
             }

             printf("\n");
             while (fgets(line, sizeof(line), savedatesidedish) != NULL){
                   printf("\t   %s", line);
             }
             fclose(savedatesidedish);

             printf("\t          ==============================          \n");
             printf("\t                 SIDE DISH DELETED   \n");
             printf("\t          ==============================          \n");

             FILE *savedelsidedish = fopen("side_dish_delete_record.txt", "a+");
             if(savedelsidedish == NULL) {
                  printf("Error opening log file.\n");
                  return;
             }

             printf("\n");
             while (fgets(line, sizeof(line), savedatedish) != NULL){
                  printf("\t   %s", line);
            }
            fclose(savedelsidedish);

             printf("\t          ==============================          \n");
             printf("\t                      DRINKS  \n");
             printf("\t          ==============================          \n");
             printf("\t          ==============================          \n");
             printf("\t                   DRINKS ADDED   \n");
             printf("\t          ==============================          \n");

             FILE *savedatesoftdrink = fopen("drinks_add_record.txt", "a+");
             if(savedatesoftdrink == NULL){
                         printf("File failed to open.");
                         return;
             }

             printf("\n");
             while (fgets(line, sizeof(line), savedatesoftdrink) != NULL){
                    printf("\t   %s", line);
             }
             fclose(savedatesoftdrink);

             printf("\t          ==============================          \n");
             printf("\t                  DRINKS DELETED   \n");
             printf("\t          ==============================          \n");

             FILE *savedelsoftdrinks = fopen("softdrinks_delete_record.txt", "a+");
             if(savedelsoftdrinks == NULL) {
                    printf("Error opening log file.\n");
                    return;
             }

             printf("\n");
             while (fgets(line, sizeof(line), savedelsoftdrinks) != NULL){
                   printf("\t   %s", line);
             }
             fclose(savedelsoftdrinks);

             printf("\t          ==============================          \n");
             printf("\t                      BEER   \n");
             printf("\t          ==============================          \n");
             printf("\t          ==============================          \n");
             printf("\t                    BEER ADDED   \n");
             printf("\t          ==============================          \n");

             FILE *savedatebeer = fopen("beer_add_record.txt", "a+");
             if(savedatebeer == NULL){
                      printf("File failed to open.");
                      return;
             }

             printf("\n");
             while (fgets(line, sizeof(line), savedatebeer) != NULL){
                     printf("\t   %s", line);
             }
             fclose(savedatebeer);

             printf("\t          ==============================          \n");
             printf("\t                    BEER DELETED   \n");
             printf("\t          ==============================          \n");

             FILE *savedelbeers = fopen("beers_delete_record.txt", "a+");
             if(savedelbeers == NULL) {
                 printf("Error opening log file.\n");
                 return;
             }

             printf("\n");
             while (fgets(line, sizeof(line), savedelbeers) != NULL){
                    printf("\t   %s", line);
             }
             fclose(savedelbeers);

             printf("\t          ==============================          \n");
             printf("\t                      JUICE   \n");
             printf("\t          ==============================          \n");
             printf("\t          ==============================          \n");
             printf("\t                    JUICE ADDED   \n");
             printf("\t          ==============================          \n");

             FILE *savedatejuice = fopen("juice_add_record.txt", "a+");
             if(savedatejuice == NULL){
                    printf("File failed to open.");
                    return;
             }

             printf("\n");
             while (fgets(line, sizeof(line), savedatejuice) != NULL){
                    printf("\t   %s", line);
             }
             fclose(savedatejuice);

             printf("\t          ==============================          \n");
             printf("\t                    JUICE DELETED  \n");
             printf("\t          ==============================          \n");

             FILE *savedeljuices = fopen("juices_delete_record.txt", "a+");
             if(savedeljuices == NULL){
                      printf("Error opening log file.\n");
                      return;
             }

             while (fgets(line, sizeof(line), savedeljuices) != NULL){
                  printf("\t   %s", line);
             }
             fclose(savedeljuices);

            printf("                  ==============================          \n\n");
            printf("\t          Press 'Enter' to continue... ");
                      getch();//meaning aning getch kay bisag unsa nga key na imo input kay iya japun basahon as true mura rag scanf ba
                      system("cls");
                      owner_menu();

}

void modify_price_menu(){

             int modif_choice;

        do{
             system("cls");
             printf("\t          ==============================          \n");
             printf("\t                  MODIFY PRICE MENU   \n");
             printf("\t          ==============================          \n\n");
             printf("\t\t [1] -> Dish\n");
             printf("\t\t [2] -> Side Dish\n");
             printf("\t\t [3] -> Drinks\n");
             printf("\t\t [4] -> Back To Owner Menu\n");
             printf("\t\t [5] -> Exit\n\n");
             printf("                  ==============================          \n");
             printf("\t           Please Enter Your Choice: ");
             scanf("%d", &modif_choice);

             switch(modif_choice){

             case 1:
                modify_dish();
                return;
                break;
             case 2:
                modify_side_dish();
                return;
                break;
             case 3:
                modify_drinks_menu();
                return;
                break;
             case 4:
                owner_menu();
                return;
                break;

               }

            }while(modif_choice != 5);

}

void modify_dish(){

             int DishModifyChoice, modifyagain, again, newPrice,  modifyAgain = 1, dish_count = 0;

             FILE *dishfile = fopen("dish.txt", "r");

             while(fscanf(dishfile, "%s %d", dishs[dish_count].dish_name, &dishs[dish_count].dish_price) == 2){
             dish_count++;
             }

             fclose(dishfile);

             if (dishfile == NULL) {
             printf("Error opening the file.\n");
             return 1;
            }
             dishfile = fopen("dish.txt", "r");
             system("cls");
             printf("\t          ==============================          \n");
             printf("\t              DISH MODIFY PRICE MENU   \n");
             printf("\t          ==============================          \n\n");
             int Dish_number = 1;

             while (fscanf(dishfile, "%49[^0-9] %d\n", dishs[dish_count].dish_name, &dishs[dish_count].dish_price) == 2) {
             printf("\t   [%d] %-25s - Php %d\n", Dish_number, dishs[dish_count].dish_name, dishs[dish_count].dish_price);
             dish_count++;
             Dish_number++;
             }
             printf("                  ==============================          \n");
             printf("\n");

             while(modifyAgain == 1){
             printf("\n\t   Enter the number of the dish you want to modify: ");
             scanf("%d", &DishModifyChoice);

             if(DishModifyChoice > 0 && DishModifyChoice <= dish_count){
             printf("\n\t   Enter the new price for %s: ", dishs[DishModifyChoice - 1].dish_name);
             scanf("%d", &newPrice);

             // Update the price in the array
             dishs[DishModifyChoice - 1].dish_price = newPrice;

             // Write the modified data back to the file
             dishfile = fopen("dish.txt", "w");
             if (dishfile == NULL) {
                printf("Error opening the file for writing.\n");
                return 1;
             }

             for (int i = 0; i < dish_count; ++i) {
                fprintf(dishfile, "%s %d\n", dishs[i].dish_name, dishs[i].dish_price);
             }

             fclose(dishfile);

               printf("\t   ===================================          ");
               printf("\n\t   Price updated successfully.\n");
               printf("\t   ===================================          ");
            }else{
              printf("\t   ===================================          ");
              printf("\n\t   Invalid choice.\n");
              printf("\t   ===================================          ");
              }

            printf("\n\t   Do you want to modify another product's price? (1 for Yes / 0 for No): ");
            scanf("%d", &modifyAgain);

            if(modifyAgain == 0){
                  modify_price_menu();
                  return;
        }
        system("cls");
    }system("cls");
}

void modify_side_dish(){

             int SideDishModifyChoice, newPrice, modifyAgain = 1;

             FILE *sidedishfile = fopen("sidedish.txt", "r");

             while(side_dish_count < MAX_SIDE_DISH && fscanf(sidedishfile, "%s %d", side_dishs[side_dish_count].Side_dish_name, &side_dishs[side_dish_count].Side_dish_price) == 2){
             side_dish_count++;
             }

             fclose(sidedishfile);

             if (sidedishfile == NULL) {
             printf("Error opening the file.\n");
             return 1;
            }
             sidedishfile = fopen("sidedish.txt", "r");
             system("cls");
             printf("\t          ==============================          \n");
             printf("\t              SIDE DISH MODIFY PRICE MENU   \n");
             printf("\t          ==============================          \n\n");
             int Side_Dish_number = 1;

             while (fscanf(sidedishfile, "%49[^0-9] %d\n", side_dishs[side_dish_count].Side_dish_name, &side_dishs[side_dish_count].Side_dish_price) == 2) {
             printf("\t   [%d] %-25s - Php %d\n", Side_Dish_number, side_dishs[side_dish_count].Side_dish_name, side_dishs[side_dish_count].Side_dish_price);
             side_dish_count++;
             Side_Dish_number++;
             }
             printf("                  ==============================          \n");
             printf("\n");

             while (modifyAgain == 1){
             printf("\n\t   Enter the number of the side dish you want to modify: ");
             scanf("%d", &SideDishModifyChoice);

            if(SideDishModifyChoice > 0 && SideDishModifyChoice <= side_dish_count){
              printf("\n\t   Enter the new price for %s: ", side_dishs[SideDishModifyChoice - 1].Side_dish_name);
              scanf("%d", &newPrice);

              // e update ang price sa array
              side_dishs[SideDishModifyChoice - 1].Side_dish_price = newPrice;

              // e write niya ang price
              sidedishfile = fopen("sidedish.txt", "w");
              if(sidedishfile == NULL){
                printf("Error opening the file for writing.\n");
                return 1;
              }

              for(int i = 0; i < side_dish_count; ++i){
                fprintf(sidedishfile, "%s %d\n", side_dishs[i].Side_dish_name, side_dishs[i].Side_dish_price);
              }

              fclose(sidedishfile);

               printf("\t   ===================================          ");
               printf("\n\t   Price updated successfully.\n");
               printf("\t   ===================================          ");
             }else{
               printf("\t   ===================================          ");
               printf("\n\t   Invalid choice.\n");
               printf("\t   ===================================          ");
              }

        printf("\n\t   Do you want to modify another side dish's price? (1 for Yes / 0 for No): ");
        scanf("%d", &modifyAgain);

        if(modifyAgain == 0){
                  modify_price_menu();
                  return;
        }
    system("cls");
    }
    system("cls");
}

void modify_drinks_menu(){

    int modif_drinks_choice;

     do{

             system("cls");
             printf("                  ==============================          \n");
             printf("                               KJB        \n ");
             printf("                           Restaurant         \n ");
             printf("                 ==============================          \n\n");
             printf("\t          ==============================          \n");
             printf("\t                  MODIFY PRICE MENU   \n");
             printf("\t          ==============================          \n\n");
             printf("\t\t [1] -> Soft Drinks\n");
             printf("\t\t [2] -> Beer\n");
             printf("\t\t [3] -> Juice\n");
             printf("\t\t [4] -> Back To Modify Price Menu\n");
             printf("\t\t [5] -> Exit\n\n");
             printf("                  ==============================          \n");
             printf("\t           Please Enter Your Choice: ");
             scanf("%d", &modif_drinks_choice);

             switch(modif_drinks_choice){

             case 1:
                 modify_soft_drinks();
                 return;
               break;
             case 2:
                 modify_beer();
                 return;
               break;
             case 3:
                 modify_juice();
                 return;
               break;
            case 4:
                modify_price_menu();
                return;
               break;

             }

         }while(modif_drinks_choice != 5);


}

void modify_soft_drinks(){

    int SoftDrinkModifyChoice, newPrice, newStocks, modifyAgain = 1;

    FILE *softdrinksfile = fopen("softdrinks.txt", "w");

    for(int i = 0; i < soft_drinks_count; ++i){
        fprintf(softdrinksfile, "%s|%s|%d|%d\n", softsdrinks[i].soft_drinks_name, softsdrinks[i].drinks_size, softsdrinks[i].soft_drinks_price, softsdrinks[i].soft_drinks_stocks);
    }

    fclose(softdrinksfile);

    if(softdrinksfile == NULL){
        printf("Error opening file for writing.\n");
        return;
    }

             system("cls");
             printf("\t          ===============================          \n");
             printf("\t           SOFT DRINKS MODIFY PRICE MENU   \n");
             printf("\t          ===============================          \n\n");
             int soft_drinks_number = 1;

             for(int i = 0; i < soft_drinks_count; ++i){
        printf("\t   [%d] %s (%s) -\t PHP %d (%d)\n", soft_drinks_number, softsdrinks[i].soft_drinks_name, softsdrinks[i].drinks_size, softsdrinks[i].soft_drinks_price, softsdrinks[i].soft_drinks_stocks);
        soft_drinks_number++;
    }
            printf("                  ==============================          \n");
             printf("\n");

    while(modifyAgain == 1){
        printf("\n\t   Enter the number of the soft drink you want to modify: ");
        scanf("%d", &SoftDrinkModifyChoice);

        if(SoftDrinkModifyChoice > 0 && SoftDrinkModifyChoice <= soft_drinks_count){
            printf("\n\t   Enter the new price for %s (%s): ", softsdrinks[SoftDrinkModifyChoice - 1].soft_drinks_name, softsdrinks[SoftDrinkModifyChoice - 1].drinks_size);
            scanf("%d", &newPrice);

            printf("\n\t   Enter the new stock value for %s (%s): ", softsdrinks[SoftDrinkModifyChoice - 1].soft_drinks_name, softsdrinks[SoftDrinkModifyChoice - 1].drinks_size);
            scanf("%d", &newStocks);

            // e update niya ang price sa array
            softsdrinks[SoftDrinkModifyChoice - 1].soft_drinks_price = newPrice;
            softsdrinks[SoftDrinkModifyChoice - 1].soft_drinks_stocks = newStocks;

            // e Write niya sa file
            softdrinksfile = fopen("softdrinks.txt", "w");
            if(softdrinksfile == NULL){
                printf("Error opening the file for writing.\n");
                return 1;
            }

            for(int i = 0; i < soft_drinks_count; ++i){
                fprintf(softdrinksfile, "%s|%s|%d|%d\n", softsdrinks[i].soft_drinks_name, softsdrinks[i].drinks_size, softsdrinks[i].soft_drinks_price, softsdrinks[i].soft_drinks_stocks);
            }

            fclose(softdrinksfile);

              printf("\t   ===================================          ");
               printf("\n\t   Price updated successfully.\n");
               printf("\t   ===================================          ");
            }else{
              printf("\t   ===================================          ");
              printf("\n\t   Invalid choice.\n");
              printf("\t   ===================================          ");
              }

        printf("\n\t   Do you want to modify another soft drink's price and stocks? (1 for Yes / 0 for No): ");
        scanf("%d", &modifyAgain);

        if(modifyAgain == 0){
                  modify_drinks_menu();
                  return;
        }
system("cls");
    }
system("cls");
}

void modify_beer(){

     int BeerModifyChoice, newPrice, newStocks, modifyAgain = 1, beer_count = 0;

    FILE *beersfile = fopen("beers.txt", "r");

    if(beersfile == NULL){
        printf("Error opening file for reading.\n");
        return 1;
    }

    while(beer_count < MAX_BEER && fscanf(beersfile, "%49[^|]|%19[^|]|%d|%d\n", beers[beer_count].beers_name, beers[beer_count].beers_size, &beers[beer_count].beers_price, &beers[beer_count].beers_stock) == 4) {
        beer_count++;
    }

    fclose(beersfile);

             system("cls");
             printf("\t          ===============================          \n");
             printf("\t              BEER MODIFY PRICE MENU   \n");
             printf("\t          ===============================          \n\n");
             int beer_number = 1;
             for (int i = 0; i < beer_count; ++i) {
             printf("\t   [%d] %s (%s) -\t PHP %d (%d)\n", beer_number, beers[i].beers_name, beers[i].beers_size, beers[i].beers_price, beers[i].beers_stock);
             beer_number++;
            }
            printf("                  ==============================          \n");
             printf("\n");

        while(modifyAgain == 1){
          printf("\n\t   Enter the number of the beer you want to modify: ");
          scanf("%d", &BeerModifyChoice);

        if(BeerModifyChoice > 0 && BeerModifyChoice <= beer_count){
            printf("\n\t   Enter the new price for %s (%s): ", beers[BeerModifyChoice - 1].beers_name, beers[BeerModifyChoice - 1].beers_size);
            scanf("%d", &newPrice);

            printf("\n\t   Enter the new stock value for %s (%s): ", beers[BeerModifyChoice - 1].beers_name, beers[BeerModifyChoice - 1].beers_size);
            scanf("%d", &newStocks);

            // e Update niya ang price sa array
            beers[BeerModifyChoice - 1].beers_price = newPrice;
            beers[BeerModifyChoice - 1].beers_stock = newStocks;

            // e Write niya ang file
            beersfile = fopen("beers.txt", "w");
            if(beersfile == NULL){
                printf("Error opening the file for writing.\n");
                return 1;
            }

            for(int i = 0; i < beer_count; ++i){
                fprintf(beersfile, "%s|%s|%d|%d\n", beers[i].beers_name, beers[i].beers_size, beers[i].beers_price, beers[i].beers_stock);
            }

            fclose(beersfile);

               printf("\t   ===================================          ");
               printf("\n\t   Price updated successfully.\n");
               printf("\t   ===================================          ");
            }else{
              printf("\t   ===================================          ");
              printf("\n\t   Invalid choice.\n");
              printf("\t   ===================================          ");
              }

        printf("\n\t   Do you want to modify another beer's price and stocks? (1 for Yes / 0 for No): ");
        scanf("%d", &modifyAgain);

        if(modifyAgain == 0){
                  modify_drinks_menu();
                  return;
        }
        system("cls");
    }
    system("cls");
}

void modify_juice(){

    int juice_number = 1, juice_count = 0, JuiceModifyChoice, newPrice, newStocks, modifyAgain = 1;

    FILE *juicesfile = fopen("juices.txt", "r");

    if(juicesfile == NULL){
        printf("Error opening file for reading.\n");
        return 1;
    }

   while(juice_count < MAX_JUICE && fscanf(juicesfile, "%49s %d %d\n", juices[juice_count].juices_name, &juices[juice_count].juices_price, &juices[juice_count].juices_stocks) == 3){
        juice_count++;
    }

    fclose(juicesfile);

             system("cls");
             printf("\t          ===============================          \n");
             printf("\t              JUICE MODIFY PRICE MENU   \n");
             printf("\t          ===============================          \n\n");
              for(int i = 0; i < juice_count; ++i){
                 printf("\t   [%d] %s -\t PHP %d (%d)\n", juice_number, juices[i].juices_name, juices[i].juices_price, juices[i].juices_stocks);
                 juice_number++;
             }
             printf("                  ==============================          \n");

    while(modifyAgain == 1){
        printf("\n\t   Enter the number of the juice you want to modify: ");
        scanf("%d", &JuiceModifyChoice);

        if(JuiceModifyChoice > 0 && JuiceModifyChoice <= juice_count){
            printf("\n\t   Enter the new price for %s: ", juices[JuiceModifyChoice - 1].juices_name);
            scanf("%d", &newPrice);

            printf("\n\t   Enter the new stock value for %s: ", juices[JuiceModifyChoice - 1].juices_name);
            scanf("%d", &newStocks);

            // e Update niya ang price sa array
            juices[JuiceModifyChoice - 1].juices_price = newPrice;
            juices[JuiceModifyChoice - 1].juices_stocks = newStocks;

            // e Write niya ang file
            juicesfile = fopen("juices.txt", "w");
            if(juicesfile == NULL){
                printf("Error opening the file for writing.\n");
                return 1;
            }

            for(int i = 0; i < juice_count; ++i){
                fprintf(juicesfile, "%s %d %d\n", juices[i].juices_name, juices[i].juices_price, juices[i].juices_stocks);
            }

            fclose(juicesfile);

               printf("\t   ===================================          ");
               printf("\n\t   Price updated successfully.\n");
               printf("\t   ===================================          ");
            }else{
              printf("\t   ===================================          ");
              printf("\n\t   Invalid choice.\n");
              printf("\t   ===================================          ");
              }

        printf("\n\t   Do you want to modify another juice's price and stocks? (1 for Yes / 0 for No): ");
        scanf("%d", &modifyAgain);

         if(modifyAgain == 0){
                  modify_drinks_menu();
                  return;
        }
        system("cls");
    }
    system("cls");
}



