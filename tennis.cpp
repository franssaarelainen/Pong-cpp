#include <iostream>
#include <conio.h>
#include <windows.h>
#include <ctime>
using namespace std;

bool gameOver; //muuttuja jolla tarkistetaan, onko pelaaja hävinnyt
const int width = 80;
const int height = 20;
const int player1x = 2;
const int player2x = 76;
int player1y, player2y, ballx, bally, balldirx, balldiry, score1, score2;
enum eDirection{UPLEFT=0, UPRIGHT, DOWNRIGHT, DOWNLEFT};
eDirection dir;

void Setup(){
    srand(time(0));
    gameOver = false;
    player1y = 8;
    player2y = 8;
    score1 = 0;
    score2 = 0;
    bally = height/2;
    ballx = width/2;
    balldirx = rand() % 2; //tulee arvo 0 tai 1, jonka perusteella satunnainen arvo 
    balldiry = rand() % 2; // arvon perusteella valitaan suunta
}


void Draw(){ //Piirtää pelin näytölle
    system("cls");

    // Yläreuna: vasemmasta oikeaan sisältäen nurkat
    for (int i = 0; i < width + 2; i++){
        cout << "#";
    }
    cout << endl;

    // Sivuseinät
    for (int i = 0; i < height; i++) { //y-suunta
        cout << "#";                    // vasen seinä
        for (int j = 0; j < width; j++){ //x-suunta
            if(i >= player1y && i < player1y+5 && j == player1x || i >= player2y && i < player2y+5 && j == player2x ){
                cout<<"#";
            }
            else if(i==bally && j == ballx){
                cout<<"O";
            }
            else{
                cout << " ";
            }
        }
        cout << "#" << endl;            // oikea seinä
    }

    // Alareuna
    for (int i = 0; i < width + 2; i++){
        cout << "#";
    }
    cout << endl;
}


void Logic(){
    cout<<"Player 1 score" << score1 << endl;
    cout<<"Player 2 score" << score2 << endl;
    if(balldirx == 0 && balldiry== 0){ //Nolla on aina negatiivisen akselin suuntaan
        bally++;
        ballx--;
    }
    else if(balldirx == 1 && balldiry == 1){
        bally--;
        ballx++;
    }
    else if(balldirx == 0 && balldiry == 1){
        bally--;
        ballx--;
    }
    else if(balldirx == 1 && balldiry == 0){
        bally++;
        ballx++;
    }

    if(bally == height-1){ // pallo osuu alaseinään
        balldiry=1;
    }
    else if(bally == 0){ // pallo osuu yläseinään
        balldiry=0;
    }
    if(bally >= player1y && bally < player1y+5 && ballx == player1x+1){ //Pallo osuu pelaajan 1 mailaan
        balldirx = 1;
    }
    else if(bally >= player2y && bally < player2y+5 && ballx == player2x-1){ //Pallo osuu pelaajan 2 mailaan
        balldirx = 0;
    }

    if(ballx == 1){ //Tarkistetaan meneekö pallo pelaajan 1 mailan ohi
        score2++;
        bally = height/2;
        ballx = width/2;
        balldirx = rand() % 2; //tulee arvo 0 tai 1, jonka perusteella satunnainen arvo 
        balldiry = rand() % 2; // arvon perusteella valitaan suunta
    }
    else if(ballx == width-1){ //Tarkistetaan meneekö pallo pelaajan 2 mailan ohi
        score1++;
        bally = height/2;
        ballx = width/2;
        balldirx = rand() % 2; //tulee arvo 0 tai 1, jonka perusteella satunnainen arvo 
        balldiry = rand() % 2; // arvon perusteella valitaan suun
    }

    
}

void Input(){
    //Funktion tarkoitus on lukea näppäimistöllä tapahtuvat asiat
    if(_kbhit()){ //Tarkistetaan onko näppäimistöä painettu
        switch (_getch()){ // luetaan mitä näppäintä on painettu
            case 'w':
                if(player1y > 0){
                    player1y--;
                }
                break;
            case 's':
                if(player1y < height-5){
                    player1y++;
                }
                break;
        }
    }

}

void AI(){
    if(bally > (player2y+1) && (player2y+5)<height && balldirx == 1){
        player2y++;
    }
    else if(bally < (player2y+1) && (player2y)>0 && balldirx == 1){
        player2y--;
    }
}


int main(){
    Setup();
    while(!gameOver){
        for(int i = 0; i<4; i++){
            Draw();
            Input();
            Logic();
        }
        AI();

        if(score1 >5 || score2>5){
            gameOver = true;
        }
    }
    return 0;

}