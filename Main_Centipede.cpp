#include <iostream>
#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
//#include <cstdlib>
//#include <time.h>

using namespace std;
using namespace sf;
// Initializing Dimensions.
// resolutionX and resolutionY determine the rendering resolution.
// Don't edit unless required. Use functions on lines 43, 44, 45 for resizing the game window.
const int resolutionX = 960;
const int resolutionY = 960;
const int boxPixelsX = 32;
const int boxPixelsY = boxPixelsX;
const int gameRows = resolutionX / boxPixelsX; // Total rows on grid
const int gameColumns = resolutionY / boxPixelsY; // Total columns on grid

// The following exist purely for readability.
const int x = 0;
const int y = 1;
const int exists = 2;
const int speed = 3;
const int wcheck =3;
const int highlevel=4;
/////////////////////////////////////////////////////////////////////////////
//                                                                         //
// Write your functions declarations here. Some have been written for you. //
//                                                                         //
/////////////////////////////////////////////////////////////////////////////
void in_anime(RenderWindow& window,int gameGrid[][gameColumns], int mushroom[][4],sf::Sprite& mushroomsSprite,sf::Sprite& wmushroomsSprite);

void drawPlayer(sf::RenderWindow& window, float player[], sf::Sprite& playerSprite);
void movePlayer(float player1[],int mushroom[][4],int n);
void collisionPlayer(float player[],int mushroom[][4], int n, int centipede[][3], int m_s_cent);

void drawBullet(sf::RenderWindow& window, float bullet[], sf::Sprite& bulletSprite);
void moveBullet(float bullet[], sf::Clock& bulletClock);

void drawMushroom(sf::RenderWindow& window, int mushroom[][4],int i, sf::Sprite& mushroomsSprite);
void collisionMushrooms(float bullet[], int  mushroom[][4], int i,sf::Clock& Mclock, int&score);
void declareMushrooms(int mushroom[][4],int n,float player[]);

void declareCentipede(int centipede[][3],int mushroom[][4], int n, int m_s_cent,int sd);
void drawCentipede(sf::RenderWindow& window, int centipede[][3], sf::Sprite& centbodySprite,int);
void moveCentipede(int centipede[][3],int mushroom[][4], int speed, int i,int n, bool&dir,int m_s_cent,int st ,int sd);
void collisionCentipede(int centipede[][3], int mushroom[][4],float bullet[],int i, int& n,int level, int&score);

void deathAnimation(sf::RenderWindow& window, float player[]);


int main()
{	// declaring GameGrid.
	int gameGrid[gameRows][gameColumns] = {0};
	srand(time(0));
	int level=0;
	int score=0;
	// Declaring RenderWindow.
	sf::RenderWindow window(sf::VideoMode(resolutionX, resolutionY), "Centipede", sf::Style::Close | sf::Style::Titlebar);

	// Used to resize your window if it's too big or too small. Use according to your needs.
	window.setSize(sf::Vector2u(640, 640)); // Recommended for 1366x768 (768p) displays.
	//window.setSize(sf::Vector2u(1280, 1280)); // Recommended for 2560x1440 (1440p) displays.
	// window.setSize(sf::Vector2u(1920, 1920)); // Recommended for 3840x2160 (4k) displays.
	
	// Used to position your window on every launch. Use according to your needs.
	window.setPosition(sf::Vector2i(100, 0));

	// Initializing Background Music.
	sf::Music bgMusic;
	bgMusic.openFromFile("Music/field_of_hopes.ogg");
	bgMusic.play();
	bgMusic.setVolume(50);


	//initializing sound effects
	sf::Sound bfire;
	sf::Sound death;
	sf::Sound levelup;

	sf::SoundBuffer bufferb;
    bufferb.loadFromFile("Sound Effects/fire1.wav");
	sf::SoundBuffer bufferd;
    bufferd.loadFromFile("Sound Effects/death.wav");
	sf::SoundBuffer bufferu;
    bufferu.loadFromFile("Sound Effects/1up.wav");

	bfire.setBuffer(bufferb);
	bfire.setVolume(40);
	bfire.setPitch(3.0);

	death.setBuffer(bufferd);
	death.setVolume(100);

	levelup.setBuffer(bufferu);
	levelup.setVolume(70);


	// Initializing Background.
	sf::Texture backgroundTexture;
	sf::Sprite backgroundSprite;
	backgroundTexture.loadFromFile("Textures/background.png");
	backgroundSprite.setTexture(backgroundTexture);
	backgroundSprite.setColor(sf::Color(255, 255, 255, 255 * 0.20)); // Reduces Opacity to 25%

	// Initializing Player Properties and Player Sprites/textures.
	float player1[4] = {};
	player1[x] = (gameRows / 2) * boxPixelsX;
	player1[y] = (gameColumns * 14.0 / 15) * boxPixelsY;// it will show in 28 Row
	player1[exists]= true;
	player1[speed]=3.0;

	sf::Texture playerTexture;
	sf::Sprite playerSprite;
	playerTexture.loadFromFile("Textures/player.png");
	playerSprite.setTexture(playerTexture);
	playerSprite.setTextureRect(sf::IntRect(0, 0, boxPixelsX, boxPixelsY));
	

	// Initializing Bullet and Bullet Sprites.

	float bullet[4] = {};
	bullet[x] = player1[x];
	bullet[y] = player1[y]- boxPixelsY*2.0/3;
	bullet[exists] = false;
	bullet[speed]= 25.0;

	sf::Clock bulletClock;
	sf::Clock bmClock;
	sf::Texture bulletTexture;
	sf::Sprite bulletSprite;

	bulletTexture.loadFromFile("Textures/bullet.png");
	bulletSprite.setTexture(bulletTexture);
	bulletSprite.setTextureRect(sf::IntRect(0, 0, boxPixelsX, boxPixelsY));
	
	//Mushrooms
	sf::Texture mushroomsTexture;
	sf::Sprite mushrooms1Sprite;
	sf::Sprite mushrooms2Sprite;
	sf::Sprite mushrooms3Sprite;
	sf::Sprite mushrooms4Sprite;
	sf::Sprite wmushrooms1Sprite;
	sf::Sprite wmushrooms2Sprite;
	sf::Sprite wmushrooms3Sprite;
	sf::Sprite wmushrooms4Sprite;

	mushroomsTexture.loadFromFile("Textures/mushroom.png");

	sf:: Clock Mclock;
	mushrooms1Sprite.setTexture(mushroomsTexture);
	mushrooms2Sprite.setTexture(mushroomsTexture);
	mushrooms3Sprite.setTexture(mushroomsTexture);
	mushrooms4Sprite.setTexture(mushroomsTexture);

	wmushrooms1Sprite.setTexture(mushroomsTexture);
	wmushrooms2Sprite.setTexture(mushroomsTexture);
	wmushrooms3Sprite.setTexture(mushroomsTexture);
	wmushrooms4Sprite.setTexture(mushroomsTexture);

	
	unsigned int Texture_Mush_size_x =  mushroomsTexture.getSize().x/4;
	unsigned int Texture_Mush_size_y = mushroomsTexture.getSize().y/2;

	mushrooms1Sprite.setTextureRect(sf::IntRect(Texture_Mush_size_x * 0, Texture_Mush_size_y * 0, boxPixelsX, boxPixelsY));
	mushrooms2Sprite.setTextureRect(sf::IntRect(Texture_Mush_size_x * 1, Texture_Mush_size_y * 0, boxPixelsX, boxPixelsY));
	mushrooms3Sprite.setTextureRect(sf::IntRect(Texture_Mush_size_x * 2, Texture_Mush_size_y * 0, boxPixelsX, boxPixelsY));
	mushrooms4Sprite.setTextureRect(sf::IntRect(Texture_Mush_size_x * 3, Texture_Mush_size_y * 0, boxPixelsX, boxPixelsY));

	wmushrooms1Sprite.setTextureRect(sf::IntRect(Texture_Mush_size_x * 0, Texture_Mush_size_y * 1, boxPixelsX, boxPixelsY));
	wmushrooms2Sprite.setTextureRect(sf::IntRect(Texture_Mush_size_x * 1, Texture_Mush_size_y * 1, boxPixelsX, boxPixelsY));
	wmushrooms3Sprite.setTextureRect(sf::IntRect(Texture_Mush_size_x * 2, Texture_Mush_size_y * 1, boxPixelsX, boxPixelsY));
	wmushrooms4Sprite.setTextureRect(sf::IntRect(Texture_Mush_size_x * 3, Texture_Mush_size_y * 1, boxPixelsX, boxPixelsY));
	
	const int c=800;
	int n=(rand()%10)+1+20;
	int mushroom[c][4]={};
	declareMushrooms(mushroom,n,player1);
	for(int i=n;i<c;i++)
		mushroom[i][exists]=false;


	// Initializing and Attatching Centipede parts:
	
	int sd=12;	//size of centipede
	const int m_s_cent=300;
	int speed_cent=2;
	int centipede[m_s_cent][3]={};
	bool dir=true; // direction of y if true move down if false move up
	declareCentipede(centipede,mushroom,n,m_s_cent, sd);

	int st=centipede[0][x];

	sf::Texture centbodyTexture;
	sf::Sprite centbody1Sprite;
	sf::Sprite centbody2Sprite;
	sf::Sprite centbody3Sprite;
	sf::Sprite centbody4Sprite;
	sf::Sprite centbody5Sprite;
	sf::Sprite centbody6Sprite;
	sf::Sprite centbody7Sprite;
	sf::Sprite centbody8Sprite;

	sf::Texture centheadTexture;
	sf::Sprite centhead1Sprite;
	sf::Sprite centhead2Sprite;
	sf::Sprite centhead3Sprite;
	sf::Sprite centhead4Sprite;
	sf::Sprite centhead5Sprite;
	sf::Sprite centhead6Sprite;
	sf::Sprite centhead7Sprite;
	sf::Sprite centhead8Sprite;

	centbodyTexture.loadFromFile("Textures/c_body_left_walk.png");
	centheadTexture.loadFromFile("Textures/c_head_left_walk.png");

	centbody1Sprite.setTexture(centbodyTexture);
	centbody2Sprite.setTexture(centbodyTexture);
	centbody3Sprite.setTexture(centbodyTexture);
	centbody4Sprite.setTexture(centbodyTexture);
	centbody5Sprite.setTexture(centbodyTexture);
	centbody6Sprite.setTexture(centbodyTexture);
	centbody7Sprite.setTexture(centbodyTexture);
	centbody8Sprite.setTexture(centbodyTexture);

	centhead1Sprite.setTexture(centheadTexture);
	centhead2Sprite.setTexture(centheadTexture);
	centhead3Sprite.setTexture(centheadTexture);
	centhead4Sprite.setTexture(centheadTexture);
	centhead5Sprite.setTexture(centheadTexture);
	centhead6Sprite.setTexture(centheadTexture);
	centhead7Sprite.setTexture(centheadTexture);
	centhead8Sprite.setTexture(centheadTexture);
	
	unsigned int Texture_Cent_size_x =centbodyTexture.getSize().x/8;
	unsigned int Texture_Cent_size_y =centbodyTexture.getSize().y/1;

	unsigned int Texture_Centh_size_x =centheadTexture.getSize().x/8;
	unsigned int Texture_Centh_size_y =centheadTexture.getSize().y/1;
	
	centbody1Sprite.setTextureRect(sf::IntRect(Texture_Cent_size_x *0, 0,boxPixelsX, boxPixelsY));
	centbody2Sprite.setTextureRect(sf::IntRect(Texture_Cent_size_x *1, 0,boxPixelsX, boxPixelsY));
	centbody3Sprite.setTextureRect(sf::IntRect(Texture_Cent_size_x *2, 0,boxPixelsX, boxPixelsY));
	centbody4Sprite.setTextureRect(sf::IntRect(Texture_Cent_size_x *3, 0,boxPixelsX, boxPixelsY));
	centbody5Sprite.setTextureRect(sf::IntRect(Texture_Cent_size_x *4, 0,boxPixelsX, boxPixelsY));
	centbody6Sprite.setTextureRect(sf::IntRect(Texture_Cent_size_x *5, 0,boxPixelsX, boxPixelsY));
	centbody7Sprite.setTextureRect(sf::IntRect(Texture_Cent_size_x *6, 0,boxPixelsX, boxPixelsY));
	centbody8Sprite.setTextureRect(sf::IntRect(Texture_Cent_size_x *7, 0,boxPixelsX, boxPixelsY));

	centhead1Sprite.setTextureRect(sf::IntRect(Texture_Centh_size_x *0, 0,boxPixelsX, boxPixelsY));
	centhead2Sprite.setTextureRect(sf::IntRect(Texture_Centh_size_x *1, 0,boxPixelsX, boxPixelsY));
	centhead3Sprite.setTextureRect(sf::IntRect(Texture_Centh_size_x *2, 0,boxPixelsX, boxPixelsY));
	centhead4Sprite.setTextureRect(sf::IntRect(Texture_Centh_size_x *3, 0,boxPixelsX, boxPixelsY));
	centhead5Sprite.setTextureRect(sf::IntRect(Texture_Centh_size_x *4, 0,boxPixelsX, boxPixelsY));
	centhead6Sprite.setTextureRect(sf::IntRect(Texture_Centh_size_x *5, 0,boxPixelsX, boxPixelsY));
	centhead7Sprite.setTextureRect(sf::IntRect(Texture_Centh_size_x *6, 0,boxPixelsX, boxPixelsY));
	centhead8Sprite.setTextureRect(sf::IntRect(Texture_Centh_size_x *7, 0,boxPixelsX, boxPixelsY));
	
	
	// initializing game grid
		// for game grid
	for(int i=0;i<n;i++){
		for(int a=0;a<gameRows;a++){
			for(int b=0; b<gameColumns;b++){
				if(b==mushroom[i][x]/boxPixelsX && a==mushroom[i][y]/boxPixelsY){
					gameGrid[a][b]=true;
				}
				else
					gameGrid[a][b]=false;
			}
		}
	}


	// for text
	sf:: Font font;
	font.loadFromFile("Fonts/tower_of_silence/towerofsilence.ttf");
	sf::Text scoreboard;
	sf::Text gameover;
	sf::Text levelboard;

    scoreboard.setFillColor(sf::Color::White);
	scoreboard.setFont(font);
	scoreboard.setPosition(resolutionX-boxPixelsX*5,0);
	scoreboard.setCharacterSize(boxPixelsY);

	levelboard.setFillColor(sf::Color::White);
	levelboard.setFont(font);

	gameover.setFillColor(sf::Color::White);
	gameover.setFont(font);

	 int run_t=0;
	//main window
	while(window.isOpen()) {
		run_t++;
		window.draw(backgroundSprite);
		window.draw(scoreboard);
		window.draw(gameover);
		window.draw(levelboard);
		///////////////////////////////////////////////////////////////
		//                                                           //
		// Call Your Functions Here. Some have been written for you. //
		// Be vary of the order you call them, SFML draws in order.  //
		//                                                           //
		///////////////////////////////////////////////////////////////

		
		if(run_t<150)
		in_anime(window,gameGrid,mushroom,mushrooms1Sprite,wmushrooms1Sprite);
		
	if(player1[exists] && run_t>150){
			scoreboard.setString(to_string(score));
			drawPlayer(window, player1, playerSprite);
		//drawPlayer(window, player2, player2Sprite); //to draw P2
		movePlayer(player1,mushroom,n);// calls function to move player
		
		// initializing game grid
		// for game grid
		for(int i=0;i<n;i++){
		for(int a=0;a<gameRows;a++){
			for(int b=0; b<gameColumns;b++){
				if(b==mushroom[i][x]/boxPixelsX && a==mushroom[i][y]/boxPixelsY){
					gameGrid[a][b]=true;
				}
				else
					gameGrid[a][b]=false;
			}
		}
		}

		//to draw mushroom
		for(int i=0;i<n;i++){
			if(mushroom[i][exists]){
				if(mushroom[i][exists] == 4){
					if(mushroom[i][wcheck])
						drawMushroom(window, mushroom,i, wmushrooms1Sprite);
					else
						drawMushroom(window, mushroom,i, mushrooms1Sprite);
				}
				if(mushroom[i][exists] == 3){
					if(mushroom[i][wcheck])
						drawMushroom(window, mushroom,i, wmushrooms2Sprite);
					else
						drawMushroom(window, mushroom,i, mushrooms2Sprite);
				}
				if(mushroom[i][exists] == 2){
					if(mushroom[i][wcheck])
						drawMushroom(window, mushroom,i, wmushrooms3Sprite);
					else
						drawMushroom(window, mushroom,i, mushrooms3Sprite);
				}
				if(mushroom[i][exists] == 1){
					if(mushroom[i][wcheck])
						drawMushroom(window, mushroom,i, wmushrooms4Sprite);
					else
						drawMushroom(window, mushroom,i, mushrooms4Sprite);
				}
				
			}
		}


		// to verify the exisstance of bullet
        if(bullet[exists] == false){// runs if bullet is not present on screen
			if (bmClock.getElapsedTime().asMilliseconds() > 80){
  			if(sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Space)){// checks if bullet fire key is pressed
	    		bfire.play();
				bullet[y]=player1[y] - boxPixelsY*1.0/5;
				bullet[x]=player1[x];
				bullet[exists] = true;// makes the bullet existance to true
				bmClock.restart();
			}
		}}
		
		// to show and move bullet
		if (bullet[exists] == true) {
			moveBullet(bullet, bulletClock);
			drawBullet(window, bullet, bulletSprite);
			
		}
		// to check collision of bullet with mushroom
		for(int i=0; i<n;i++){
			if(mushroom[i][exists]){
				collisionMushrooms(bullet,mushroom,i,Mclock,score);
			}
		}
		//to display en move centipede:
		
		for(int i=0;i<m_s_cent;i++){
			if(centipede[i][exists]){
				if(run_t%8==0){
					if(centipede[i+1][exists])
					drawCentipede(window, centipede, centbody1Sprite,i);
					else
					drawCentipede(window, centipede, centhead1Sprite,i);
				}
					
				if(run_t%8==1){
					if(centipede[i+1][exists])
					drawCentipede(window, centipede, centbody2Sprite,i);
					else
					drawCentipede(window, centipede, centhead2Sprite,i);
				}
				if(run_t%8==2){
					if(centipede[i+1][exists])
					drawCentipede(window, centipede, centbody3Sprite,i);
					else
					drawCentipede(window, centipede, centhead3Sprite,i);
				}
				if(run_t%8==3){
					if(centipede[i+1][exists])
					drawCentipede(window, centipede, centbody4Sprite,i);
					else
					drawCentipede(window, centipede, centhead4Sprite,i);
				}
				if(run_t%8==4){
					if(centipede[i+1][exists])
					drawCentipede(window, centipede, centbody5Sprite,i);
					else
					drawCentipede(window, centipede, centhead5Sprite,i);
				}
				if(run_t%8==5){
					if(centipede[i+1][exists])
					drawCentipede(window, centipede, centbody6Sprite,i);
					else
					drawCentipede(window, centipede, centhead6Sprite,i);
				}
				if(run_t%8==6){
					if(centipede[i+1][exists])
					drawCentipede(window, centipede, centbody7Sprite,i);
					else
					drawCentipede(window, centipede, centhead7Sprite,i);
				}
				if(run_t%8==7){
					if(centipede[i+1][exists])
					drawCentipede(window, centipede, centbody8Sprite,i);
					else
					drawCentipede(window, centipede, centhead8Sprite,i);
				}

				

				moveCentipede(centipede,mushroom,speed_cent,i,n,dir,m_s_cent,st,sd);
			}
			
		}
		//detection of bullet collision with centipede
		for(int i=0;i<m_s_cent;i++){
			collisionCentipede(centipede, mushroom, bullet, i,n,level,score);
		}

		// to check if level upgradation:
		bool l=true;
		for(int i=0; i<m_s_cent;i++){
			if(centipede[i][exists])
				l=false;
		}
		// implementing the requirements for new level
		if(l){
			level++;
			levelup.play();
			if(level%highlevel==0)
				speed_cent*=2;
			declareCentipede(centipede,mushroom,n,m_s_cent, sd);
			declareMushrooms(mushroom,n,player1);
			st=centipede[0][x];
			//for centipede colors
			if(level%2==0){
				centhead1Sprite.setColor(sf::Color::Red);
				centhead2Sprite.setColor(sf::Color::Red);
				centhead3Sprite.setColor(sf::Color::Red);
				centhead4Sprite.setColor(sf::Color::Red);
				centhead5Sprite.setColor(sf::Color::Red);
				centhead6Sprite.setColor(sf::Color::Red);
				centhead7Sprite.setColor(sf::Color::Red);
				centhead8Sprite.setColor(sf::Color::Red);
			}
			else if(level%3==0){
				centhead1Sprite.setColor(sf::Color::Cyan);
				centhead2Sprite.setColor(sf::Color::Cyan);
				centhead3Sprite.setColor(sf::Color::Cyan);
				centhead4Sprite.setColor(sf::Color::Cyan);
				centhead5Sprite.setColor(sf::Color::Cyan);
				centhead6Sprite.setColor(sf::Color::Cyan);
				centhead7Sprite.setColor(sf::Color::Cyan);
				centhead8Sprite.setColor(sf::Color::Cyan);
			}
			else if(level%5==0){
				centhead1Sprite.setColor(sf::Color::Magenta);
				centhead2Sprite.setColor(sf::Color::Magenta);
				centhead3Sprite.setColor(sf::Color::Magenta);
				centhead4Sprite.setColor(sf::Color::Magenta);
				centhead5Sprite.setColor(sf::Color::Magenta);
				centhead6Sprite.setColor(sf::Color::Magenta);
				centhead7Sprite.setColor(sf::Color::Magenta);
				centhead8Sprite.setColor(sf::Color::Magenta);
			}
			else{
				centhead1Sprite.setColor(sf::Color::Green);
				centhead2Sprite.setColor(sf::Color::Green);
				centhead3Sprite.setColor(sf::Color::Green);
				centhead4Sprite.setColor(sf::Color::Green);
				centhead5Sprite.setColor(sf::Color::Green);
				centhead6Sprite.setColor(sf::Color::Green);
				centhead7Sprite.setColor(sf::Color::Green);
				centhead8Sprite.setColor(sf::Color::Green);
			}
		}
		

		//calling functions for death checks of player
		collisionPlayer( player1,mushroom, n,centipede,m_s_cent);
		if(!player1[exists]){
			bgMusic.stop();// totop background music
			death.play();// to play death sound effect
			//deathAnimation(window,player1);

			//to initialize things to display after player death
			scoreboard.setPosition(4*boxPixelsX,resolutionY/2+2*boxPixelsY);
			scoreboard.setCharacterSize(2*boxPixelsY);
			scoreboard.setString("Score "+to_string(score));

			gameover.setPosition(boxPixelsY,7*boxPixelsX);
			gameover.setCharacterSize(4*boxPixelsY);
			gameover.setString("!!! GAME OVER !!!");
			
			levelboard.setPosition(4*boxPixelsX,resolutionY/2+6*boxPixelsY);
			levelboard.setCharacterSize(2*boxPixelsY);
			levelboard.setString("Levels Cleared "+to_string(level));
		}
	}
		
		// to check if close button is pressed
		sf::Event e;
		while (window.pollEvent(e)) {
			if (e.type == sf::Event::Closed) {
				return 0;
			}
		}
		window.display();
		window.clear();
	}

}

////////////////////////////////////////////////////////////////////////////
//                                                                        //
// Write your functions definitions here. Some have been written for you. //
//                                                                        //
////////////////////////////////////////////////////////////////////////////

// for starting animation
void in_anime(RenderWindow& window,int gameGrid[][gameColumns], int mushroom[][4],sf::Sprite& mushroomSprite,sf::Sprite& wmushroomSprite){
	static short int fx=0,fy=0,c=0;
	for(int a=fy;a<gameRows;a++){
		for(int b=(a<fx)?fx:0;b<gameColumns;b++){
			if(gameGrid[a][b]==1){
				mushroomSprite.setPosition(b*boxPixelsX,a*boxPixelsY);
				window.draw(mushroomSprite);
			}
			else if(gameGrid[a][b]==0){
				wmushroomSprite.setPosition(b*boxPixelsX,a*boxPixelsY);
				window.draw(wmushroomSprite);
			}
		}
	}
	c++;
	if(c%5==0)
		fx++;
	if(fx%boxPixelsY==0){
		fy++;
		fx=0;
	}
		

}


// to declare mushroom array

void declareMushrooms(int mushroom[][4],int n, float player[]){
	int kx=0,ky=0;
	bool b=true;

	// to check that position of mushroom is not repeated nor the mushroom overlays the player
	for(int i=0;i<n;i++){
		if(mushroom[i][exists]==false){
		do{
			b=true;
			kx= (rand()%gameColumns+1)*boxPixelsX;
			ky= (rand()%(gameRows-2)+2)*boxPixelsY;
			if(((player[y]>ky-0.9*boxPixelsY && player[y] <=ky+0.9*boxPixelsY) &&(player[x]>kx-0.9*boxPixelsX && player[x]<kx+0.9*boxPixelsX) )|| (kx>=resolutionX-5*boxPixelsX && ky<=boxPixelsY ))
				b=false;
			for(int j=0;j<i;j++){
				if(mushroom[j][x]==kx && mushroom[j][y]==ky && mushroom[j][exists])
					b=false;
				
			}
		}while(!b);

		mushroom[i][x]= kx;
		mushroom[i][y]= ky;
		//cout<<kx<<'\t'<<ky<<endl;
		mushroom[i][exists]=4;//existance is 4as there are 4 sprites
		mushroom[i][wcheck]=false;
		}
		

	}
	
}


// to draw Player
void drawPlayer(RenderWindow& window, float player[], Sprite& playerSprite) {
	playerSprite.setPosition(player[x], player[y]);
	window.draw(playerSprite);
}
// to move player
void movePlayer(float player1[],int mushroom[][4],int n){
	float ps = player1[speed];
	float pupx=player1[x];
	float pupy=player1[y];
    if(sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Left) && (player1[x]>=0+ps))//this will move player to left if it is in screeen ; x-cordinate is above zero+playerspeed.
        pupx-=ps;
    if(sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Right) && (player1[x]<=resolutionX-(boxPixelsX+ps)))//this will move player to right if it is in screeen ; x-cordinate is below etreme left-boxpixel.
        pupx+=ps;
    if(sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Up) && (player1[y]>=resolutionY-(5*boxPixelsY+ps)))//this will move player up if it is in playerarea; y-cordinate is above half of screen resolution.
        pupy-=ps;
    if(sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Down) && (player1[y]<=resolutionY-(boxPixelsY)))//this will move player down if it is in screeen ; y-cordinate is below etreme bottom.
        pupy+=ps;

	bool b=true;
	for(int i=0;i<n;i++){
		if(mushroom[i][exists]&& (pupy>mushroom[i][y]-0.8*boxPixelsY && pupy <=mushroom[i][y]+0.8*boxPixelsY) &&(pupx>mushroom[i][x]-0.8*boxPixelsX && pupx<mushroom[i][x]+0.8*boxPixelsX))
			b=false;
	}
	
	if(b){
		player1[x]=pupx;
		player1[y]=pupy;
	}
}


// to  check for death of player
void collisionPlayer(float player[],int mushroom[][4], int n, int centipede[][3], int m_s_cent){
	// collision with white mushroom
	for(int i=0;i<n;i++){
		if(mushroom[i][wcheck] && mushroom[i][exists]  && (player[y]>mushroom[i][y]-0.9*boxPixelsY && player[y] <=mushroom[i][y]+0.9*boxPixelsY) &&(player[x]>mushroom[i][x]-0.9*boxPixelsX && player[x]<mushroom[i][x]+0.9*boxPixelsX)){
			player[exists]=false;
		}
	}
	//collision with centipede
	for(int i=0;i<m_s_cent;i++){
		if(centipede[i][exists] && (player[y]>=centipede[i][y]-boxPixelsY/2 && player[y] <=centipede[i][y]+boxPixelsY/2) &&(player[x]>=centipede[i][x]-boxPixelsX/2 && player[x]<=centipede[i][x]+boxPixelsX/2) ){
			player[exists]=false;
		}
	}
}


// to move bullet
void moveBullet(float bullet[], sf::Clock& bulletClock) {
	if (bulletClock.getElapsedTime().asMilliseconds() < 15)
		return;
	float bs= bullet[speed];
	bulletClock.restart();
	bullet[y] -= bs;
	
	if (bullet[y] < -32)
		bullet[exists] = false;
}

// to draw bullet
void drawBullet(sf::RenderWindow& window, float bullet[], sf::Sprite& bulletSprite) {
	bulletSprite.setPosition(bullet[x], bullet[y]);
	window.draw(bulletSprite);
}


//to draw mushrooms
void drawMushroom(sf::RenderWindow& window, int mushroom[][4],int i, sf::Sprite& mushroomsSprite) {
	mushroomsSprite.setPosition(mushroom[i][x], mushroom[i][y]);
	window.draw(mushroomsSprite);
}


//to check bullet collision with mushrooms and updation of score
void collisionMushrooms(float bullet[], int  mushroom[][4], int i,sf::Clock& Mclock, int&score){
	//if (Mclock.getElapsedTime().asMilliseconds() < 20)
	//	return;
	//Mclock.restart();

	if( (bullet[y]>mushroom[i][y] && bullet[y] <=mushroom[i][y]+boxPixelsY) &&(bullet[x]>mushroom[i][x]-boxPixelsX/2 && bullet[x]<mushroom[i][x]+boxPixelsX/2)){
		bullet[exists]=false;
		if(mushroom[i][exists]>1)
			mushroom[i][exists] -=2;
		bullet[x]=-5;
		bullet[y]=-5;
		if(!mushroom[i][exists])
			score+=1;
		//cout<<"\n\n\t"<<mushroom[i][exists]<<endl;
		
	}
}


// to declare centipede

void declareCentipede(int centipede[][3],int mushroom[][4], int n, int m_s_cent,int sd){
	int st;//starting position.
	bool u=false;
	const int m_y=-1*boxPixelsY;
	
	st=(rand()%(gameColumns-15))*boxPixelsX;
	
	for(int i=0; i<sd;i++){
			centipede[i][x]=st+i*boxPixelsX;
			centipede[i][y]=m_y;
			centipede[i][exists]=true;
	}
	for(int i=sd; i<m_s_cent;i++){
		centipede[i][exists]=false;
	}
}


//to draw centipede
void drawCentipede(sf::RenderWindow& window, int centipede[][3], sf::Sprite& centbodySprite,int i){
	centbodySprite.setPosition(centipede[i][x], centipede[i][y]);
	window.draw(centbodySprite);

}


// to move centipede and restrict in player area. Also, after five iterations a new head will pop up
void moveCentipede(int centipede[][3],int mushroom[][4], int speed, int i, int n,bool& dir,int m_s_cent,int st,int sd){
	int kx= centipede[i][x];
	int ky= centipede[i][y];
	//to check for first
	if(ky<0&& kx>=st+(sd)*boxPixelsX)
		ky+=boxPixelsY;

	// to add extra head
	
	static int count=1;
	if(count%5==0){
		count++;
		for(int k=0;k<m_s_cent-1;k++){
			if(centipede[k][exists]==false && centipede[k-1][exists]==false && centipede[k+1][exists]==false){
				centipede[k][exists]=true;
				centipede[k][x]=resolutionX-2*boxPixelsX;
				centipede[k][y]=resolutionY-3*boxPixelsY;
				break;
			}
		}
	}
	
	// to check movement along x
	if((centipede[i][y]/boxPixelsY)%2){
		kx+=speed;
	}
	else{
		kx-=speed;
	}
	//check for y

	// boundary checks to move in y
	if(kx>=resolutionX-boxPixelsX || kx<0 ){
		if(ky>=resolutionY-boxPixelsY && dir==true){
			dir=false;
			count++;
		}
		if(ky<=resolutionY-5*boxPixelsY){
			dir=true;
		}

		if(!dir)
			ky-=boxPixelsY;
		else
			ky+=boxPixelsY;
	} 
	// mushroom check to move in y
	else{
		for(int j=0;j<n;j++){
			if((mushroom[j][exists] && kx>mushroom[j][x]-boxPixelsX && kx<mushroom[j][x]+boxPixelsX) && (ky>mushroom[j][y]-boxPixelsY/2 && ky <=mushroom[j][y]+boxPixelsY/2)){
				if(ky>=resolutionY-boxPixelsY && dir==true){
					dir=false;
					count++;
				}
				if(ky<=resolutionY-5*boxPixelsY){
					dir=true;
				}
					

				if(!dir)
					ky-=boxPixelsY;
				else
					ky+=boxPixelsY;

				if(centipede[i+1][exists]==false && mushroom[j][exists]>1 && !mushroom[j][wcheck]);
					//mushroom[j][exists]-=1;
			}
		}
	}
	
	
// updation of coordinates of centipede
	centipede[i][x]=kx;
	centipede[i][y]=ky;
}

// check bullet collision with centipede and updation of score.

void collisionCentipede(int centipede[][3], int mushroom[][4],float bullet[],int i, int& n,int level, int&score){
	if( centipede[i][exists] && (bullet[y]>=centipede[i][y] && bullet[y] <=centipede[i][y]+boxPixelsY) &&(bullet[x]>=centipede[i][x]-boxPixelsX/2 && bullet[x]<=centipede[i][x]+boxPixelsX/2)){
		//nullification of centipede element
		if(level<highlevel){
			if(centipede[i+1][exists]==false){
				for(int k=i;k>=0 && centipede[k][exists];--k){
					centipede[k][exists]=false;
					score+=20;
				}
			}
			else{
				centipede[i][exists] =false;
				score+=10;
			}
		}
		else{
			centipede[i][exists] =false;
			if(!centipede[i+1][exists])
				score+=20;
			else
				score+=10;
		}
		
		//creation of mushroom 
		if(centipede[i][y]<resolutionY-5*boxPixelsY)
			mushroom[n][wcheck]=false;
		else
			mushroom[n][wcheck]=true;
		mushroom[n][x]=centipede[i][x];
		mushroom[n][y]=centipede[i][y];
		mushroom[n][exists]=4;
		n++;
		//nullification of bullet
		bullet[x]=-5;
		bullet[y]=-5;
		bullet[exists]=false;
		
	}
}


/*void deathAnimation(sf::RenderWindow& window, float player[]){
	static int c=0,a=0;
	
	if(c%300==0)
		a++;
	//Mushrooms
	sf::Texture explosionTexture;
	sf::Sprite explosionSprite;

	explosionTexture.loadFromFile("Textures/death.png");

	explosionSprite.setTexture(explosionTexture);
	explosionSprite.setPosition(player[x],player[y]);
	window.draw(explosionSprite);
	
	unsigned int Texture_size_x =  explosionTexture.getSize().x/10;
	unsigned int Texture_size_y =  explosionTexture.getSize().y/2;
	if(a<10)
		explosionSprite.setTextureRect(sf::IntRect(Texture_size_x * a, Texture_size_y * 0, boxPixelsX, boxPixelsY));
	else
		explosionSprite.setTextureRect(sf::IntRect(Texture_size_x * a, Texture_size_y * 1, boxPixelsX, boxPixelsY));
	if(a==10)
		a=0;
	c++;
}*/