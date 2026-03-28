#include<iostream>
#include<ctime>
#include<cctype>
#include<stdlib.h>
#include<string.h>
#include<vector>
#include<algorithm>
#include<array>
#include<windows.h>
#include<chrono>
#include<thread>

using namespace std;

string cards[]={"AF","2F","3F","4F","5F","6F","7F","8F","9F","10F","KF","QF","JF",
                "AS","2S","3S","4S","5S","6S","7S","8S","9S","10S","KS","QS","JS",
                "AD","2D","3D","4D","5D","6D","7D","8D","9D","10D","KD","QD","JD",
                "AH","2H","3H","4H","5H","6H","7H","8H","9H","10H","KH","QH","JH"};

vector <pair<string, bool>> validity = {{"AF", false},{"AS",false}, {"AD",false},{"AH",false},
                                        {"8F", false},{"8S",false}, {"8D",false},{"8H",false},
                                        {"KF", false},{"KS",false}, {"KD",false},{"KH",false},
                                        {"JF", false},{"JS",false}, {"JD",false},{"JH",false},
                                        {"3F", false},{"3S",false}, {"3D",false},{"3H",false},
                                        {"2F", false},{"2S",false}, {"2D",false},{"2H",false}};


vector<string> player_cards;
vector<string> computer_cards;
vector<string> playing_cards;
vector<string> combo;
vector<string> moves;

char called;
string starter_card;
string my_move;
string counter;
char player_card_alpha;
char my_move_alpha;
string upper_card;
string initial_answer;
string called_card;
char choice;
int length_of_my_move;
string card_picked;
char single_or_multiple;
string hint;
int call_id; 
bool used = false;      
int size = sizeof(cards)/sizeof(cards[0]);

void shuffle();
void start_game();
void player_move();
void computer_move();
char get_alphas(string word);
void kick_back();
void jump_computer();
void question();
void player_throws_ace();
bool computer_picks_two();
bool computer_picks_three();
bool is_card_valid(string card);
bool is_in_player_cards(char card);
bool is_in_computer_cards(char card);
void reduce_player_cards(string card);
void reduce_computer_cards(string card);
void reduce_playing_cards(string card);
void increase_player_cards();
void increase_computer_cards();
void increase_playing_cards();
void print_player_cards();
void print_computer_cards();
void print_playing_cards();
bool computer_has_ace_or_two();
bool computer_has_ace_or_three();
bool print_winner();
bool check_for_combo(vector<string>& combo, int n);
vector<string> create_combo(vector<string>&comp_cards);
vector<string> mastery(vector<string> &cards);
void arrange_and_deploy(vector<string>&comp_cards);
void print_card_on_top();
bool computer_has_jump();
string toLowerCase(string word);
string toUpperCase(string word);
bool is_in_player_cardss(string card_passed);
bool is_in_computer_cardss(string card);
bool computer_throws_three();
void computer_throws_two();
void computer_questions();
void computer_kicks_back();
void computer_throws_ace();
void computer_to_player();
bool cast_mark(string card);
bool has_been_used(string card);
bool can_end_game();
void rearrange();
int computer_status();
int player_status();
void print_status();
bool has_number(const string &card);
int get_numbers(const string &card);
vector<string> mastery(vector<string> &cards);


int main(int argc, char *argv[]){

    srand(time(0));
    starter_card = "KS";
    
    start_game();
    print_status();
    cast_mark(starter_card);
    player_move();
    while(1){
            

             if(playing_cards.empty()){
                rearrange();
             }


            print_playing_cards();
            print_player_cards();
            computer_move();
            print_status();
            print_card_on_top();
                 if(print_winner()){
                    return 0;
                }
            print_playing_cards();
            print_computer_cards();
            computer_to_player();
            print_card_on_top();
            print_status();
            print_player_cards();

                if(print_winner()){
                    return 0;
            }
    }

}



void shuffle(){
        for (int i = size - 1; i > 0; i--) {
        int j = rand() % (i + 1); 
        std::swap(cards[i], cards[j]); 
    }

};


string toLowerCase(string word){
    for(char &c : word){
        c = tolower(c);
    }
    return word;
};



string toUpperCase(string word){
    for(char &c: word){
        if(isalpha(c)){
        c = toupper(c);
        }
    }
    return word;
}


void start_game(){
    shuffle();
   
    //allocating the player four cards
   
    for(int i = 0; i < 4; i++){
        player_cards.push_back(cards[i]);
       
    }
    print_player_cards();
   
    cout<<endl;
    //allocating the computer four cards
    //cout<<"This are the cards allocated to the computer"<<endl;
    for(int i = 4; i < 8; i++){
        computer_cards.push_back(cards[i]);
      
    }
    print_computer_cards();
    cout<<endl;

    starter_card = cards[8];
    char calling = cards[8][0];

    //cout<<"These are playing cards"<<endl;
    for(int i = 9; i<size; i++){
        playing_cards.push_back(cards[i]);
        //cout<<playing_cards[i-9]<<"  ";
    }

    print_playing_cards();
    cout<<"\nThe starter card is : "<<starter_card<<endl;

}


void print_player_cards(){
    cout<<endl;

    cout<<"These are the player cards : ";
    cout<<"[";
     for(const auto &player_card : player_cards){
        if(!player_card.empty()){
        cout<<player_card<<" ";
        }
    }
     cout<<"]"<<endl;
     cout<<"-------------------------------------------------------------------------------------\n";
}


void print_computer_cards(){
    cout<<endl;
    cout<<"These are the computer cards : ";
    cout<<"[";
     for(const auto &computer_card : computer_cards){
        if(!computer_card.empty()){
        cout<<computer_card<<" ";
        }
    }
     cout<<"]"<<endl;
     cout<<"--------------------------------------------------------------------------------------\n";
}


void print_playing_cards(){
    cout<<"These are the playing cards\n";
    cout<<"[";
     for(const auto &playing_card : playing_cards){
        if(!playing_card.empty()){
        cout<<playing_card<<" ";
        }
    }
     cout<<"]"<<endl;
}

void player_move(){
    do{
    cout<<"Are you placing or picking a card ( place / pick ) : ";
    cin>>initial_answer;
    initial_answer = toLowerCase(initial_answer);
    }while(initial_answer != "place" && initial_answer != "pick");

    if(initial_answer == "place"){
        cout<<endl;
        do{
        cout<<"Place multiple or single (S/M) : ";
        cin>>single_or_multiple;
        single_or_multiple = tolower(single_or_multiple);
        }while(single_or_multiple != 's' && single_or_multiple != 'm');
        cout<<endl;
                    if(single_or_multiple == 'S' || single_or_multiple == 's'){

                        do{
                           cout<<"Place your card : ";
                           cin>>my_move;
                           my_move = toUpperCase(my_move);
                        }
                        while(!(is_in_player_cardss(my_move)) &&  !(get_alphas(my_move) == get_alphas(starter_card)) && !(my_move[0]==starter_card[0]) && (!(my_move[1] == starter_card[1])));


                           cout<<"\nYour move was : "<<my_move<<endl;
                           bool valid_move = false;

                           for(int i = 0; i < playing_cards.size(); i++){
                             if((my_move[0] == 'A' && is_card_valid(my_move) || (my_move[0] == starter_card[0]) || (my_move[1] == starter_card[1]) ||(get_alphas(my_move) == get_alphas(starter_card))) && is_card_valid(my_move)){
                                  valid_move = true;
                                  starter_card = my_move;
                             }
                           }
                         if(valid_move == false){
                                cout<<"Invalid card :("<<endl;
                                cout<<"The card on top is still: "<<starter_card<<endl;
                                print_player_cards();
                         } 
                         else{
                               cout<<"Your move is valid \n";
                               reduce_player_cards(my_move);
                               cout<<"The card on top is now: "<<starter_card<<endl;
                         }
                    }
                    else if(single_or_multiple == 'M' || single_or_multiple == 'm'){
                           string combos;
                           int n;
                           do{
                           int counter = 0;
                           cout<<"Enter no. of cards for combo : ";
                           cin>>n;
                           
                           }while(n <= 0);
                           

                          for(int i = 0; i< n; i++){

                        do{

                           cout<<"Enter card "<<i+1<<" : ";
                           cin>>combos;
                           combos = toUpperCase(combos);

                        }while(!(combos[0] == 'A') && !is_in_player_cardss(combos) && !(get_alphas(combos) == get_alphas(starter_card)) && !(combos[0]==starter_card[0]) && (!(combos[1] == starter_card[1])));


                           if((is_in_player_cardss(combos))&&(is_in_player_cards(combos[1]) || is_in_player_cards(combos[2]) ||(combos[1] == starter_card[1])) || get_alphas(combos) == get_alphas(starter_card) || (combos[0]==starter_card[0])){
                                starter_card = combos;
                                reduce_player_cards(combos);
                                cout<<"Valid move!!"<<endl;
                                cout<<"The card on top is now : "<<starter_card<<endl;
                           }
                              else{
                                cout<<"Invalid entry"<<endl;
                              }
                           
                           } 
        
                    }
    }
    else{
        cout<<"The player is picking a card..."<<endl;
        Sleep(1500);
        cout<<endl;
        increase_player_cards();
       
    }

            
} 


 void player_throws_ace(){
   cout<<endl;
   cast_mark(starter_card);
   char card_called;
   do{
   cout<<"Call any card : ";
   cin>>card_called;
  
   card_called = toupper(card_called);
   }while(card_called != 'F' && card_called != 'D' && card_called != 'H' && card_called != 'S' );
   
   hint[0] = card_called;
   if(is_in_computer_cards(card_called)){
         for(const auto &comp_card: computer_cards){
            if(comp_card[1] == card_called || comp_card[2] == card_called ||get_alphas(comp_card) == card_called){
                starter_card = comp_card;
                reduce_computer_cards(starter_card);
                    vector <string> results = mastery(computer_cards);

                  
                    if(results.size() >= 1){
                        arrange_and_deploy(results);
                    }
            

                break;
            }
         }
         cout<<"The computer had :"<<starter_card<<endl;
       
         cout<<"The card on top is : "<<starter_card<<endl;
         
   }
   else{

       if(starter_card.length() == 2)
       {
           starter_card[1] = hint[0];
       }
       else if(starter_card.length() == 3){
        starter_card[2] = hint[0];
       }
       cout<<"Computer does not have that card"<<endl;
       cout<<"The computer has picked a card"<<endl;
       increase_computer_cards();
       cout<<"The card on top is : "<<starter_card<<endl;
   }
   
return;

};


bool is_card_valid(string card){
      for (int i = 0; i< 52; i++){
        if(card == cards[i]){
            return true;
        }
      }
      return false;
};


void reduce_player_cards(string card){
    player_cards.erase(remove(player_cards.begin(), player_cards.end(), card), player_cards.end());
    cout<<endl;
   
};


void reduce_computer_cards(string card){
    computer_cards.erase(remove(computer_cards.begin(), computer_cards.end(), card),computer_cards.end());
    cout<<endl;
}


bool is_in_player_cards(char card){
    for(const auto &player_card : player_cards){
          if(player_card[0] == card){
            return true;
          }
        }
        cout<<endl;
        return false;
    }


bool is_in_player_cardss(string card_passed){
    for(const auto& card : player_cards){
            if(card_passed == card){
                return true;
            }
    }
    return false;
};


char get_alphas(string word){
     for (int i = 1; word[i] != '\0'; i++){
        if(isalpha(word[i])){
            return word[i];
        }
     }

}


void increase_player_cards(){
        card_picked = playing_cards[playing_cards.size()-1];
        cout<<"You picked : "<<card_picked<<endl;
        player_cards.push_back(card_picked);  
        reduce_playing_cards(card_picked);
        cout<<endl;
        starter_card = starter_card;
        cout<<"Card on top is : "<<starter_card<<endl;
        cout<<endl;
      
}

void increase_computer_cards(){
        string card = playing_cards.back(); 
        cout<<"The computer picked : "<<card;
        computer_cards.push_back(card);    
        reduce_playing_cards(card);
        cout<<endl;
        starter_card = starter_card;
        cout<<"Card on top is : "<<starter_card<<endl;
        
};

void reduce_playing_cards(string card){
    playing_cards.erase(remove(playing_cards.begin(), playing_cards.end(), card),playing_cards.end());
    cout<<endl;
    print_playing_cards();
    cout<<endl;
   
}


bool is_in_computer_cards(char card){
     for(const auto &computer_card : computer_cards){
          if(computer_card[1] == card || computer_card[2] == card || get_alphas(computer_card)== card){
            starter_card = computer_card;
            return true;
          }
        }
        cout<<endl;
        return false;
};


bool cast_mark(string card){
      for(int i = 0; i < validity.size(); i++){
        if(validity[i].first == card){
            validity[i].second = true;
            return true;
        }
      }
      return false;
};


bool has_been_used(string card){  
    for(int i = 0; i < validity.size(); i++){
        if(validity[i].second == true && validity[i].first ==card){
            return true;
        }
    }
    return false;

}


bool computer_has_ace_or_two(){
       for(const auto &computer_card : computer_cards){
           if(computer_card[0]=='A' || computer_card[0]=='2')  {
                starter_card = computer_card;
                cout<<endl;
                cout<<"The computer had an alternative of : "<<starter_card<<endl;
                cout<<"The card on top is : "<<starter_card<<endl;
                               
                reduce_computer_cards(computer_card);
                cout<<endl;
                return true;
           }
        }
        cout<<endl;
        return false;
    };



bool computer_has_ace_or_three(){
   for(const auto&computer_card: computer_cards){
    if(computer_card[0] == 'A' || computer_card[0] == '3'){
        starter_card = computer_card;
        cout<<endl;
        cout<<"The computer had an alternative of : "<<starter_card<<endl;
        cout<<"The card on top is : "<<starter_card<<endl;
        cout<<endl;
        reduce_computer_cards(computer_card);
        return true;
    }
   }
   return false;
};



bool computer_picks_two(){
    if(!computer_has_ace_or_two()){
        increase_computer_cards();
        increase_computer_cards();
        return true;
    }
    return false;

}


bool computer_picks_three(){
    if(!computer_has_ace_or_three()){
        increase_computer_cards();
        increase_computer_cards();
        increase_computer_cards();
        return true;
    }
  return false;
}


void question(){
    increase_player_cards();
}



void kick_back(){
    increase_player_cards();
}

bool print_winner(){
 
    if(player_cards.empty() && can_end_game()){
        cout<<endl;
        cout<<"                          ****************************************************************\n";
        cout<<"                                                        You win!!"<<endl;
        cout<<"                          ****************************************************************\n";
        return true;
    }
    else if(computer_cards.empty() && can_end_game()){
        cout<<endl;
        cout<<"                          ***************************************************************\n";
        cout<<"                                                         You Lose!!"<<endl;
        cout<<"                          ***************************************************************\n";
        return true;
    }
    return false;

}


void print_card_on_top(){
    cout<<endl;
    cout<<"                       ...................................................................\n";
    cout<<"                                             The card on top is : "<<starter_card<<endl;
    cout<<"                       ...................................................................\n";
    cout<<endl; 
};


vector <string> create_combo(vector<string>&comp_cards){
     vector <string> flower;
     vector <string> spade;
     vector <string> diamond;
     vector <string> heart;
     vector <string> clown = {"0","1","2","3","4","5","6","7","8","9"};
    for(const auto &computer_card : computer_cards){
         if(computer_card[1] == 'F' || get_alphas(computer_card) == 'F'){
            flower.push_back(computer_card);
         }
         else if(computer_card[1] == 'S' || get_alphas(computer_card) == 'S'){
            spade.push_back(computer_card);
         }
         else if(computer_card[1] == 'D' || get_alphas(computer_card) == 'D'){
            diamond.push_back(computer_card);
         }
         else if(computer_card[1] == 'H' || get_alphas(computer_card) == 'H'){
            heart.push_back(computer_card);
         }
    }
    char key;
    if(starter_card.length() == 2){
          key = starter_card[1];
    }
    else{
         key = starter_card[2];
    }
     if(key == 'F' && (flower.size() > 1)){
        return flower;
     }
     else if(key == 'S' && (spade.size() > 1)){
        return spade;
     }
     else if(key == 'D' && (diamond.size() > 1)){
        return diamond;
     }
     else if(key=='H' && (heart.size() > 1)){
        return heart;
     }
     else{
        return clown;
     }

}


void arrange_and_deploy(vector<string>&comp_cards){
     for(int i = 0; i < comp_cards.size(); i++){
        
        reduce_computer_cards(comp_cards[i]);
        starter_card = comp_cards[i];
     }
};


void computer_move(){
    if(starter_card[0] == 'J' && !has_been_used(starter_card)){
        increase_player_cards();
        starter_card = starter_card;
        cast_mark(starter_card);
     }
    if((starter_card[0]== 'Q' || starter_card[0] == '8') && has_been_used(starter_card)==false){
        cast_mark(starter_card);
        increase_player_cards();
        
        
    }
    if(starter_card[0] == 'K' && has_been_used(starter_card) == false){
        increase_player_cards();
        cast_mark(starter_card);
    }


    if(starter_card[0] == '2'  && has_been_used(starter_card) == false){
      
      if(computer_picks_two()){
          cast_mark(starter_card);    
      }

        
    } 
    else if(starter_card[0] == '3' && has_been_used(starter_card) == false){ 
        if(computer_picks_three()){
            cast_mark(starter_card);
        }     
    }
   
    
   
    else if(starter_card[0] == 'A'  && !has_been_used(starter_card)){
        starter_card = starter_card;
        cast_mark(starter_card);
        player_throws_ace();
        
    }

    else{ 
            vector <string> results = mastery(computer_cards);
            bool found = false;
                if(results.size() == 0){
                            for(const auto &computer_card : computer_cards){
                            if(computer_card[0] == starter_card[0] || computer_card[1] == starter_card[1] || get_alphas(computer_card) == get_alphas(starter_card))
                                {
                                found = true;                                                                                 
                                starter_card = computer_card;
                                reduce_computer_cards(starter_card);
                                }
                        }
                }
                else if(results.size() >= 1){
                    arrange_and_deploy(results);
                    found = true;
                }
            
                if(found == false){
                increase_computer_cards();
                }
                

    }

}


void computer_to_player(){

    if((starter_card[0]== 'Q' || starter_card[0] == '8') && has_been_used(starter_card)==false){
        reduce_computer_cards(starter_card);
        increase_computer_cards();
        cast_mark(starter_card);
        
    }

    if(starter_card[0] == 'K' && !has_been_used(starter_card)){
        reduce_computer_cards(starter_card);
        increase_computer_cards();
        cast_mark(starter_card);
    }

    if(starter_card[0] == 'J' && !has_been_used(starter_card)){
        reduce_computer_cards(starter_card);
        increase_computer_cards();
        cast_mark(starter_card);
     }



  if(starter_card[0] == '2'  && has_been_used(starter_card) == false){
        cast_mark(starter_card);
        string answer;


        do{
        cout<<"Pick two or counter with A or 2 (pick / counter) : ";
        cin>>answer;
        answer = toLowerCase(answer);
        } while(!(answer=="pick") && !(answer == "counter"));


        if(answer == "pick"){
            increase_player_cards();
            increase_player_cards();
        }
        else if(answer == "counter"){
            string counter_move;
            do{
            cout<<"Place card to counter with : "; 
            cin>>counter_move;
            counter_move = toUpperCase(counter_move);
            }
            while(counter_move[0]=='2' && counter_move[0]== 'A');


            if(is_in_player_cardss(counter_move) && counter_move[0] == '2'){
                starter_card = counter_move;
                reduce_player_cards(counter_move);
            }
            else if(is_in_player_cardss(counter_move) && counter_move[0] == 'A'){
                starter_card = counter_move;
                player_throws_ace();
            }
        }


    }
     else if(starter_card[0] == '3' && has_been_used(starter_card) == false){

        
       if(starter_card[0] == '3'  && has_been_used(starter_card) == false){
        cast_mark(starter_card);
        string answer;
        do{
        cout<<"Pick three or counter with A or 3 (pick/counter) : ";
        cin>>answer;
        answer = toLowerCase(answer);

        }while(!(answer == "pick")  && !(answer == "counter"));

        if(answer == "pick"){
            increase_player_cards();
            increase_player_cards();
            increase_player_cards();
        }
        else if(answer == "counter"){
            string counter_move;
            counter_move = toUpperCase(counter_move);
            do{
            cout<<"Place card to counter with : "; 
            cin>>counter_move;
            counter_move = toLowerCase(counter_move);
            }
            while(!counter_move[0]== '3' && !counter_move[0]== 'A');


            if(is_in_player_cardss(counter_move) && counter_move[0] == '3'){
                starter_card = counter_move;
                reduce_player_cards(counter_move);
            }
            else if(is_in_player_cardss(counter_move) && counter_move[0] == 'A'){
                starter_card = counter_move;
                reduce_player_cards(starter_card);
                player_throws_ace();
            }
        }
        
         }
     }
    else if(starter_card[0] == 'A'  && !has_been_used(starter_card)){
        string response;
        char calling_for = get_alphas(computer_cards[0]);
        cout<<"The computer is calling for : "<<calling_for<<endl;


        do{
        cout<<"Place that card or pick (place / pick) : ";
        cin>>response;
        response = toLowerCase(response);
        }
        while(response != "pick" && response != "place");


        //altering the starter card to align with the card that has been called
        if(starter_card.length() == 2){
            starter_card[0]  = called;
            starter_card[1] = calling_for;
        
        }
        else {
            starter_card = calling_for;
        }


       //CREATE COMBO FROM HERE
        if(response == "pick"){
            increase_player_cards();
        }

        else if(response == "place"){
            string counter_move;
            do{
                cout<<"Enter move : ";
                cin>>counter_move;
                counter_move = toUpperCase(counter_move);
            }while(!counter_move[0] == 'A' && !(counter_move[0] == starter_card[0]) && !(starter_card[1] == starter_card[1]) &&!(get_alphas(starter_card) == get_alphas(starter_card)));

            if(counter_move[0] == 'A' || (counter_move[0] == starter_card[0]) || (starter_card[1] == starter_card[1]) || (get_alphas(starter_card) == get_alphas(starter_card))){
                     starter_card = counter_move;
                     reduce_player_cards(counter_move);
            }
       
        }
        cast_mark(starter_card);
    }

    else{
        player_move();
    }


}


bool can_end_game(){
    if(  starter_card[0] != 'K' && starter_card[0] != 'J' && starter_card[0] != '8' 
      && starter_card[0] != '2' && starter_card[0] != '3' && starter_card[0] != 'Q'){
        return true;
      }
    return false;

}



void rearrange(){
    for(int i = 0; i < 52; i++){
        if(!is_in_player_cardss(cards[i]) && !is_in_computer_cardss(cards[i]) && cards[i] != starter_card  && playing_cards.empty() == true){
            playing_cards.push_back(cards[i]);
        }
    }
}



bool is_in_computer_cardss(string card_passed){
    for(const auto& card : computer_cards){
            if(card_passed == card){
                return true;
            }
    }
    return false;
};


int computer_status(){
    if(computer_cards.size() == 1 && computer_cards[0][0] != 'K' && computer_cards[0][0] != 'Q'&& computer_cards[0][0] != 'J' 
    && computer_cards[0][0] != 'J'&& computer_cards[0][0] != '2' && computer_cards[0][0] != '3' && computer_cards[0][0] != 'A'){
           return 0;
     }
     else if(computer_cards.empty() && !can_end_game()){
          return 1;
     }
    return 2;
}


int player_status(){
    if(player_cards.size() == 1 && player_cards[0][0] != 'K' && player_cards[0][0] != 'Q'&& player_cards[0][0] != 'J' 
    && player_cards[0][0] != 'J'&& player_cards[0][0] != '2' && player_cards[0][0] != '3' && player_cards[0][0] != '2'){
           return 0;
     }
     
     else if(player_cards.empty() && !can_end_game()){
          return 1;
     }
     return 2;

}


void print_status(){

        string computer_message, player_message;
        if(computer_status() == 0){
            computer_message = "Kadi";
        }
        else if(computer_status() == 1){
            computer_message = "cardless";
        }
        else if(computer_status() == 2){
             computer_message = "Not yet";

        }

         if(player_status() == 0){
            player_message = "Kadi";
        }
          else if(player_status() == 1){
            player_message = "cardless";
        }

        else if(player_status() == 2){
             player_message = "Not yet";

        }


        cout<<"~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~\n";
        cout<<"Computer status : "<<computer_message<<"                   Player status : "<<player_message<<endl;
        cout<<"~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~\n";
       
}


vector<string> mastery(vector<string> &cards){
         vector<string> kick_back;
         vector<string> jump;
         vector<string> question;
         vector<string> eight;
         vector<string> ace;
         vector<string> ten;
         vector<string> nine;
         vector<string> seven;
         vector<string> six;
         vector<string> five;
         vector<string> four;
         vector<string> three;
         vector<string> two;

         for(const auto& card: cards){
                  if(card[0] == 'K'){
                  kick_back.push_back(card);
            }else if(card[0] == 'J'){
                jump.push_back(card);
            }else if(card[0] == 'Q'){
                question.push_back(card);
            }else if(card[0] == '8'){
                eight.push_back(card);
            }else if(card[0] == 'A'){               
                ace.push_back(card);
            }else if(card[0] == '1'){
                ten.push_back(card);
            }else if(card[0] == '9'){
                nine.push_back(card);
            }else if(card[0] == '7'){
                seven.push_back(card);
            }else if(card[0] == '6'){
                six.push_back(card);    
            }else if(card[0] == '5'){
                five.push_back(card);
            }else if(card[0] == '4'){
                four.push_back(card);
            }else if(card[0] == '3'){
                three.push_back(card);
            }else if(card[0] == '2'){
                two.push_back(card);
            }
         }
         

        vector<vector<string>> new_cards = {kick_back, jump, question, eight, ace, ten, nine, seven, six, five, four, three, two};
      
        vector<string> moves;
        vector<string> combo;
        string guide = starter_card;
    
     for(const auto& new_card : new_cards){
        for(const auto &card: new_card){
          
          
                        if((guide[0] == card[0] || get_alphas(guide) == get_alphas(card) || guide[1] == card[1])){
                                moves.push_back(card);
                                
                                if(has_number(guide) && has_number(card) ){
                                        if(get_numbers(guide) == get_numbers(card)){
                                            guide = card;
                            
                                        }
                                        else if(get_numbers(guide) != get_numbers(card)){
                                            moves.erase(remove(moves.begin(), moves.end(), moves[moves.size() - 1]),moves.end());
                                        }}
                                else if(has_number(guide) && !has_number(card)){
                                        guide = card;
                                     
                                }
                                else if(!has_number(guide) && has_number(card)){
                                        guide = card;
                                
                                }
                               else if(!has_number(guide) && !has_number(card)){
                                        guide = card;
                                     
                               }
                        }     
                        
        
     }
     };

    if(moves.size() > 1){
          return moves;
    }

}


int get_numbers(const string &card){
       string number;

       for (char c : card){
            if(isdigit(c)){
                number+=c;
            }
       }
       return stoi(number);

};


bool has_number(const string &card){
        for (char c : card){
            if(isdigit(c) && c != '8'){
                return true;
            }
       }
       return false;

};