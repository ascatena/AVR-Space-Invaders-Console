/*
* spaceInvadersProject.c
*
* Created: 20/07/2024 06:21:29 p. m.
* Author : Adriano Scatena
*/

//Librerias utilizadas
#include <stdint.h>
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <avr/eeprom.h>
#include <avr/io.h>
#include <avr/interrupt.h>
#include <avr/sleep.h>
#include "ssd1306.h"
#include "twi.h"
#include "font.h"
#define F_CPU 16000000UL				//Se define la frecuencia de 16KHz para la biblioteca delay.h
#include "util/delay.h"
#include "avr/sfr_defs.h"


//Definición de Addres del display
uint8_t addr = SSD1306_ADDRESS;										// Dirección del dispositivo SSD1306 en el bus I2C
//Definición de los Bitmaps del juego
const unsigned char InvaderTopGfx [8][2] = {
	{0b00011000, 0b00000000},
	{0b00111100, 0b00000000},
	{0b01111110, 0b00000000},
	{0b11011011, 0b00000000},
	{0b11111111, 0b00000000},
	{0b00100100, 0b00000000},
	{0b01011010, 0b00000000},
	{0b10100101, 0b00000000}
};
const unsigned char InvaderTopGfxDead [8][2] = {
	{0b00011000, 0b00000000},
	{0b00111100, 0b00000000},
	{0b01111110, 0b00000000},
	{0b11011011, 0b00000000},
	{0b11111111, 0b00000000},
	{0b01011010, 0b00000000},
	{0b10000001, 0b00000000},
	{0b01000010, 0b00000000}
};
const unsigned char InvaderMiddleGfx [8][2] = {
	{0b00100000, 0b10000000},
	{0b00010001, 0b00000000},
	{0b00111111, 0b10000000},
	{0b01101110, 0b11000000},
	{0b11111111, 0b11100000},
	{0b10111111, 0b10100000},
	{0b10100000, 0b10100000},
	{0b00011011, 0b00000000}
};
const unsigned char InvaderMiddleGfxDead [8][2] = {
	{0b00100000, 0b10000000},
	{0b00010001, 0b00000000},
	{0b10111111, 0b10100000},
	{0b10101110, 0b10100000},
	{0b11111111, 0b11100000},
	{0b00111111, 0b10000000},
	{0b00100000, 0b10000000},
	{0b01000000, 0b01000000}
};
const unsigned char InvaderBottomGfx [8][2] = {
	{0b00001111, 0b00000000},
	{0b01111111, 0b11100000},
	{0b11111111, 0b11110000},
	{0b11100110, 0b01110000},
	{0b11111111, 0b11110000},
	{0b00111001, 0b11000000},
	{0b01100110, 0b01100000},
	{0b00110000, 0b11000000}
};
const unsigned char InvaderBottomGfxDead [8][2] = {
	{0b00001111, 0b00000000},
	{0b01111111, 0b11100000},
	{0b11111111, 0b11110000},
	{0b11100110, 0b01110000},
	{0b11111111, 0b11110000},
	{0b00111001, 0b11000000},
	{0b01000110, 0b00100000},
	{0b10000000, 0b00010000}
};
const unsigned char TankGfx[8][2] = {
	{0b00000010, 0b00000000},
	{0b00000111, 0b00000000},
	{0b00000111, 0b00000000},
	{0b01111111, 0b11110000},
	{0b11111111, 0b11111000},
	{0b11111111, 0b11111000},
	{0b11111111, 0b11111000},
	{0b11111111, 0b11111000},
};
static const unsigned char  MissileGfx[8][2] = {
	{0b10000000, 0b00000000},
	{0b10000000, 0b00000000},
	{0b10000000, 0b00000000},
	{0b10000000, 0b00000000}
};
static const unsigned char ExplosionGfx [8][2] = {
	{0b00001000, 0b10000000},
	{0b01000101, 0b00010000},
	{0b00100000, 0b00100000},
	{0b00010000, 0b01000000},
	{0b11000000, 0b00011000},
	{0b00010000, 0b01000000},
	{0b00100101, 0b00100000},
	{0b01001000, 0b10010000}
};
const unsigned char MotherShipGfx[8][2] = {
	{0b00111111, 0b11111100},
	{0b01101101, 0b10110110},
	{0b11111111, 0b11111111},
	{0b00111001, 0b10011100}
};
static const unsigned char AlienBombGfx[8][2] = {
	{0b10000000, 0b00000000},
	{0b01000000, 0b00000000},
	{0b10000000, 0b00000000},
	{0b01000000, 0b00000000}
};
static const unsigned char BaseGfx [8][2] = {
	{0b00011111,0b11111000},
	{0b01111111,0b11111110},
	{0b11111111,0b11111111},
	{0b11111111,0b11111111},
	{0b11111111,0b11111111},
	{0b11111000,0b00011111},
	{0b11100000,0b00000111},
	{0b11100000,0b00000111}
};
static const unsigned char BaseGfx2 [8][2] = {
	{0b00011111,0b10001000},
	{0b01111111,0b10011110},
	{0b11111111,0b10111111},
	{0b11111111,0b01111111},
	{0b11111111,0b11111111},
	{0b11111000,0b00011111},
	{0b11100000,0b00000111},
	{0b11100000,0b00000111}
};
static const unsigned char BaseGfx3 [8][2] = {
	{0b00010111,0b00001000},
	{0b01110011,0b00011110},
	{0b11000110,0b00111111},
	{0b11101110,0b01111111},
	{0b11011110,0b01111111},
	{0b11111000,0b00011111},
	{0b11100000,0b00000111},
	{0b11100000,0b00000111}
};
static const unsigned char BaseGfx4 [8][2] = {
	{0b00010000,0b00001000},
	{0b01100011,0b00011000},
	{0b11000110,0b00010010},
	{0b11100010,0b00110000},
	{0b11000010,0b00100111},
	{0b11101000,0b00000011},
	{0b11000000,0b00000111},
	{0b11100000,0b00000111}
};
static const unsigned char BaseGfx5 [8][2] = {
	{0b00000000,0b00000000},
	{0b00000000,0b00000000},
	{0b00000000,0b00000000},
	{0b00000000,0b00000000},
	{0b00000000,0b00000000},
	{0b00000000,0b00000000},
	{0b00000000,0b00000000},
	{0b00000000,0b00000000}
};

//Seteo de Timer1 (16 bits)
#define PRESCALER 1024												// Valor del prescaler
#define TARGET_SECONDS 10											// Número de segundos objetivo
#define DEBOUNCE_COUNT 10											// Número de veces que debe mantenerse el estado

// Caracteristicas de los aliens (en pixeles)
#define NUM_ALIEN_COLUMNS 7
#define NUM_ALIEN_ROWS 3
#define X_START_OFFSET 6
#define SPACE_BETWEEN_ALIEN_COLUMNS 5
#define LARGEST_ALIEN_WIDTH 11
#define SPACE_BETWEEN_ROWS 9
#define INVADERS_DROP_BY 4											// Cta. de pixeles que se mueven haca abajo
#define INVADERS_SPEED 12											// Cuanto más grande más baja será la velocidad
#define INVADER_HEIGHT 8
#define EXPLOSION_GFX_TIME 7										// tiempo que permanece la explosión en pantalla
#define INVADERS_Y_START MOTHERSHIP_HEIGHT-1
unsigned char AlienWidth[3]={8,11,12};								// Anchos respectivos a los aliens Top, Middle y Bottom
#define AMOUNT_TO_DROP_BY_PER_LEVEL 4								// Cuantos pixeles bajan por nivel los aliens
#define LEVEL_TO_RESET_TO_START_HEIGHT 4							// Establece el multiplo del nivel al cual se resetea la posición de los alines
#define ALIEN_X_MOVE_AMOUNT 1										// Cuanto se mueven los aliens al iniciar el movimiento

// Caracterisiticas de las bombas
#define CHANCEOFBOMBDROPPING 20										// Controla la función random que genera las bombas, más grandes, menos chances
#define BOMB_HEIGHT 4
#define BOMB_WIDTH 2
#define MAXBOMBS 3													// Maximo numero de bombas que pueden estar en pantalla a la vez

// Características del jugador
#define TANKGFX_WIDTH 13
#define TANKGFX_HEIGHT 8
#define PLAYER_X_MOVE_AMOUNT 2										// Cta de movimiento del jugador
#define LIVES 5														// Vidas iniciales
#define PLAYER_EXPLOSION_TIME 10									// Contador del tiempo que permanece la explosión en pantalla
#define PLAYER_Y_START 56											// Posición en Y donde aparece el jugador						
#define PLAYER_X_START (SCREEN_WIDTH-TANKGFX_WIDTH)/2				// Posición en X del mismo

// Caracteristicas de la Mystership/Mothership
#define MOTHERSHIP_HEIGHT 4
#define MOTHERSHIP_WIDTH 16
#define MOTHERSHIP_SPEED 2
#define MOTHERSHIP_SPAWN_CHANCE 250									//Controla la funcion random que la hace aparece, más grande, menos chances
#define DISPLAY_MOTHERSHIP_BONUS_TIME 20							// Contador de cuanto tiempo se dibuja el score que da al impactar

// Carac. de las bases
#define BASE_WIDTH 16
#define BASE_HEIGHT 8
#define BASE_Y 46
#define NUM_BASES 4													// Numero total de bases										

// Caracteristicas del misil
#define MISSILE_HEIGHT 3
#define MISSILE_WIDTH 1
#define MISSILE_SPEED 4												// Cantidad de pixeles que se mueve en Y por cada animación

//	Def. del estado de los objetos
#define ACTIVE 0
#define EXPLODING 1
#define DESTROYED 2

//	Def. del estado de las bases
#define ONE_HIT 1
#define TWO_HIT 2
#define THREE_HIT 3
#define BASE_DESTROYED 4

// Input settings													// Configuración del nombre de los Pines respecto de los botones
#define RIGHT_BUT PD5
#define LEFT_BUT  PD6
#define FIRE_BUT PD4

// Caracteristicas del display
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64

// Variables para la animación del juego
signed char AlienXMoveAmount=2;
signed char InvadersMoveCounter;									//Contador regresivo, cuenta según los aliens que estén en pantalla, cuando llega a 0 mueve los aliens
bool AnimationFrame=false;											// Elige que animación se muestra, true: vivos, false: muertos;
bool Dropped=false;													// Lleva la condición de si deben bajar o no

// Mothership
signed char MotherShipSpeed;
unsigned int MotherShipBonus;
char MotherShipBonusStr[12];			
signed int MotherShipBonusXPos;										// Posición en x donde se muestra el bonus
unsigned char MotherShipBonusCounter;								// Cuanto tiempo queda el bonus en pantalla

//Score																// Cadenas de carac que cuargan el valor de HiScore, Score, Vidas y Nivel
uint16_t HiScore;
bool GameInPlay=false;
char HiScoreStr[16];
char ScoreStr[16];
char LivesStr[2];
char LevelStr[8];

// Estructuras del juego											// Estructuras de los objetos del juego
typedef struct
{
	signed int X; signed int Y;						//Coordenadas X e Y del objeto
	unsigned int Status;								//0 activo, 1 explotando, 2 destruido
	//0 no hit, 1 un disparo, 2 dos disparos... 5 destruido
}GameObjectStruct;
typedef struct
{
	GameObjectStruct Ord;						//Ord guarda las coord y el estado del Alien
	unsigned char ExplosionGfxCounter;			//Contador del tiempo que permanece la explosión en pantalla
}AlienStruct;
typedef struct {
	GameObjectStruct Ord;
	unsigned int Score;
	unsigned char Lives;
	unsigned char Level;
	unsigned char AliensDestroyed;    // Contador de los aliens destruidos por el jugador
	unsigned char AlienSpeed;         // Lleva el conteo de la velocidad que adoptarán los aliens
	unsigned char ExplosionGfxCounter; // Contador del tiempo que permanece la explosión en pantalla
}PlayerStruct;

AlienStruct  Alien[NUM_ALIEN_COLUMNS][NUM_ALIEN_ROWS];			// Estructura de los aliens con 7 Columnas y 3 filas
AlienStruct MotherShip;
PlayerStruct Player;
GameObjectStruct Missile;
GameObjectStruct AlienBomb[MAXBOMBS];							// 3 bombas máx
GameObjectStruct Base[NUM_BASES];								// 4 bases
static const int TOTAL_ALIENS=NUM_ALIEN_COLUMNS*NUM_ALIEN_ROWS; // cantidad total de aliens

// Declaración de funciones de timer y Interrut
void setupTimer1(void);
void setup_interrupt(void);
uint16_t segs = 0;												// Contador de cada 1 segundo
bool inactivo=false;											// Variable que controla la inactividad
bool Pausa=false;												// Variable que controla el estado de pausa	

// Declaración de funciones
void InitAliens(int Ystart);
void InitPlayer(void);
void InitBases(void);
int RightMostPos(void);
int LeftMostPos(void);
void AlienControl(void);
void PlayerControl(void);
void MissileControl(void);
void MotherShipPhysics(void);
void Animation(void);
void CheckCollisions(void);
void MotherShipCollisions(void);
void MissileAndAlienCollisions(void);
bool Collision(GameObjectStruct Obj1,unsigned char Width1,unsigned char Height1,GameObjectStruct Obj2,unsigned char Width2,unsigned char Height2);
uint8_t digitalRead(uint8_t );
int32_t my_random(int32_t);
uint8_t GetScoreForAlien(int);
void AttractScreen(void);
void MoveBombs(void);
void DropBomb(void);
void BombCollisions(void);
void PlayerHit(void);
void LoseLife(void);
void GameOver(void);
void DisplayPlayerAndLives(PlayerStruct *Player);
void NextLevel(PlayerStruct *Player);
void NewGame(void);

// Rutina de servicio de interrupción Externa
ISR(INT0_vect) {
	if(GameInPlay && digitalRead(PD2)==0)
		Pausa=!Pausa;											//Si el juego está activo y está pulsado el botón cambia el estado de pausa.
}
// Rutina de servicio de interrupción Interna
ISR(TIMER1_COMPA_vect) {
	segs++;														// Po cada segundo aumenta
	if (segs >= TARGET_SECONDS) {								// se compara con los segundos deseados
		inactivo=true;
		segs = 0;
	}
}

int main(void)
{
	// Seteo pin de interrupción PD2
	DDRD &= ~(1 << DDD2);												//PD2 como input
	PORTD |= (1 << PORTD2);												// Activo pull-up interno
	// Configuro los pines como entradas con pull-ups internas
	DDRD &= ~(1 << RIGHT_BUT) & ~(1 << LEFT_BUT ) & ~(1 << FIRE_BUT);	// Configuro los pines como entradas
	PORTD |= (1 << RIGHT_BUT) | (1 << LEFT_BUT ) | (1 << FIRE_BUT);		// Activo las resistencias pull-up internas

	DDRB |= (1 << PB5);													// Configuro el pin PB5 (led integrado) como entrada para luego utilizar en estado de pausa
	setup_interrupt();													// Se setea la interrupci´n externa y se habilita el modo sleep y las interrupciones gobales
	setupTimer1();														// Seteo Timer1 en como CTC y Compara cada 1 segundo
	
	// Escritura de la EEPROM para el HighScore
	eeprom_read_block(&HiScore, (void*)0, sizeof(HiScore));				//Leo que está guardado en la direccion 0 de la EEPROM y lo guardo en HighScore. (void*)0 podría ser NULL también
	if (HiScore == 65535) {												// Si se llegó al valor máximo (los 16 bits en 1)
		HiScore = 0;
		// Escribo HiScore=0 en la dirección 0 de la EEPROM
		eeprom_write_block(&HiScore, (void*)0, sizeof(HiScore));
	}
	
// Inicializo el display
	SSD1306_Init (addr);
	SSD1306_ClearScreen();												//Borro lo que haya en pantalla
	SSD1306_UpdateScreen(addr);
	
	sleep_mode();														//Entra en modo sleep inmediatamente luego de la configuración

	while(1) {
		if(!GameInPlay){
			TIMSK1 |= (1 << OCIE1A);									//Habilito la interrupción por CTC
			if (!inactivo)										
			AttractScreen();											//Pantala de inicio del juego si no hay inactividad
			else{
			TIMSK1 &= ~(1 << OCIE1A);									// Desactivo Interrup. Int. para que no saque de modo sleep al micro
			SSD1306_ClearScreen();			
			SSD1306_UpdateScreen(addr);									// Limpio la pantalla
			sleep_mode();												// Entra en modo de bajo consumo
			segs=0;														// Establece el valor del contador (no del Timer 1) a 0
			inactivo=false;												// Al salir de sleep, vuelve falsa inactivo para volver a la pantalla de inicio.
				}
			}
		if (GameInPlay && Pausa)										//Estado de pausa cn su bloque retardante
		{
		while (Pausa==true) {
			PORTB |= (1 << PB5);										//Se mantiene enciendido el Led13 mientra esté en pausa
			}
		}
		else if(GameInPlay && !Pausa){									//Estado de juego activo
			PORTB &= ~(1 << PB5);										//Se apaga el led en caso de encendido por pausa
			TIMSK1 = 0;													// Deshabilito las interrupciones del Timer 1
			if(Player.Ord.Status==ACTIVE) {								//Se ejecuta el juego 
				AlienControl();
				MoveBombs();
				MotherShipPhysics();
				PlayerControl();
				MissileControl();
				CheckCollisions();
			}
			Animation();												//Se muestra en el display lo resultado del calcuo previo
		}
	}
	// valor de retorno
	return 0;
}

//FUNCIONES del juego
void AttractScreen()
{
	SSD1306_ClearScreen();										//Defino la pantalla de inicio
	SSD1306_DrawStringCenter("Play",0);
	SSD1306_DrawStringCenter("Space Invaders",12);
	SSD1306_DrawStringCenter("Press Fire to start",32);
	SSD1306_DrawStringCenter("Hi Score     ",48);
	SSD1306_SetPosition(80,6);
	utoa(HiScore,HiScoreStr,10);
	SSD1306_DrawString(HiScoreStr);
	SSD1306_UpdateScreen(addr);
	
	if(digitalRead(FIRE_BUT)==0){								//Si se presiona Fire entra a Estado de juego activo y entra a NewGame
		GameInPlay=true;
		NewGame();
	}
	// Si se pulsa LEFT y RIGHT se reinicia el HighScore
	if((digitalRead(LEFT_BUT)==0)&&(digitalRead(RIGHT_BUT)==0))
	{
		HiScore=0;
		eeprom_update_word((uint16_t*)0, HiScore);
	}
	if((digitalRead(LEFT_BUT)==0)||(digitalRead(RIGHT_BUT)==0))
	segs=0;														// Establece el valor del contador (no del Timer 1) a 0 si hay actividad
}
void NewGame(){
	InitPlayer();										//Inicializo Jugador y Bases
	InitBases();
	NextLevel(&Player);									
}
void InitAliens(int YStart)  {
	//Inicialización de los aliens
	for(int across=0;across<NUM_ALIEN_COLUMNS;across++)  {
		for(int down=0;down<NUM_ALIEN_ROWS;down++)  {
			Alien[across][down].Ord.X=X_START_OFFSET+(across*(LARGEST_ALIEN_WIDTH+SPACE_BETWEEN_ALIEN_COLUMNS))-(AlienWidth[down]/2);
			Alien[across][down].Ord.Y=YStart+(down*SPACE_BETWEEN_ROWS);
			Alien[across][down].Ord.Status = ACTIVE;
			Alien[across][down].ExplosionGfxCounter=EXPLOSION_GFX_TIME;
		}
	}
	//Inicialización de la MotherShip
	MotherShip.Ord.Y=0;
	MotherShip.Ord.X=0;
	MotherShip.Ord.Status=DESTROYED;
	// Inicialización de las bombas
	for(int i = 0; i < MAXBOMBS; i++) {
		AlienBomb[i].Status = DESTROYED;
		AlienBomb[i].X = 0;
		AlienBomb[i].Y = 0;
	}
}
void InitPlayer()  {
	//Inicialización del jugador
	Player.Ord.Y=PLAYER_Y_START;
	Player.Ord.X=PLAYER_X_START;
	Player.Ord.Status=ACTIVE;
	Missile.Status=DESTROYED;
	Player.AliensDestroyed=0;
	Player.Score=0;
	Player.Level=0;
	Player.Lives=LIVES;
}
void InitBases()  {
	// Inicialización de las bases protectoras ya espaciadas
	int Spacing=(SCREEN_WIDTH-(NUM_BASES*BASE_WIDTH))/NUM_BASES;
	for(int i=0;i<NUM_BASES;i++)
	{
		Base[i].X=(i*Spacing)+(i*BASE_WIDTH)+(Spacing/2);
		Base[i].Y=BASE_Y;
		Base[i].Status=ACTIVE;
	}
}
void MotherShipPhysics()  {
	if(MotherShip.Ord.Status==ACTIVE)  {							//Si apareció, entonces se mueve
		MotherShip.Ord.X+=MotherShipSpeed;
		if(MotherShipSpeed>0)										// Si se mueve a la der., chequeo si llego al margen y se destruye si es asi
		{
			if(MotherShip.Ord.X+MOTHERSHIP_WIDTH>=SCREEN_WIDTH)
			{
				MotherShip.Ord.Status=DESTROYED;
			}
		}
		else
		{
			if(MotherShip.Ord.X<0)									// Si se mueve a la izq., chequeo si llego al margen	 y se destuye si es asi		
			{
				MotherShip.Ord.Status=DESTROYED;
			}
		}
		
	}
	else  {
		// Se inicia el estado de la othership por random
		if(my_random(MOTHERSHIP_SPAWN_CHANCE)==1)
		{
			MotherShip.Ord.Status=ACTIVE;
			//Randomizo donde aparece si izquierda o derecha
			if(my_random(2)==1) 
			{
				MotherShip.Ord.X=SCREEN_WIDTH-MOTHERSHIP_WIDTH;
				MotherShipSpeed=-MOTHERSHIP_SPEED;         // if we go in here swaps to right to left
			}
			else
			{
				MotherShip.Ord.X=0;
				MotherShipSpeed=MOTHERSHIP_SPEED;  // set to go left ot right
			}
		}
	}
}
void AlienControl()
{
	int RightPos=RightMostPos();
	int LeftPos=LeftMostPos();
	if((InvadersMoveCounter--)<0)
	{
		if((RightPos+AlienXMoveAmount>=SCREEN_WIDTH) || (LeftPos+AlienXMoveAmount<0))  //Si están al margen izq o der el más alejado
		{
			AlienXMoveAmount=-AlienXMoveAmount;											// Invierto la dirección en x
			Dropped=true;																// Variable de que deben bajar se activa
		}
		/*Actualizo las coord de los aliens*/
		for(int Across=0;Across<NUM_ALIEN_COLUMNS;Across++)
		{
			for(int Down=0;Down<NUM_ALIEN_ROWS;Down++)
			{
				if(Alien[Across][Down].Ord.Status==ACTIVE)
				{
					if(Dropped==false){
					Alien[Across][Down].Ord.X+=AlienXMoveAmount;}
					else{
						Alien[Across][Down].Ord.Y+=INVADERS_DROP_BY;
					}
				}
			}
		}
		Dropped=false;
		InvadersMoveCounter=INVADERS_SPEED;
		AnimationFrame=!AnimationFrame;													//Intercambia entre un fram y el otro
	}
	if(my_random(CHANCEOFBOMBDROPPING)==1){												//Inicializa las bombas de manera random
	DropBomb();}
}
void MoveBombs(){								//Mueve las bombas en el eje Y si se crearon
	for(int i=0;i<MAXBOMBS;i++){
		if(AlienBomb[i].Status==ACTIVE)
		AlienBomb[i].Y+=2;
	}
}
void DropBomb()  {
	
	bool Free = false;
	unsigned char ActiveCols[NUM_ALIEN_COLUMNS];
	unsigned char BombIdx = 0;

	//Chequeo si hay lugar para bomba libre
	while ((Free == false) && (BombIdx < MAXBOMBS)) {
		if (AlienBomb[BombIdx].Status == DESTROYED)
		Free = true;
		else
		BombIdx++;
	}

	if (Free)  {
		//Si ha lugar eliju un alien para que caiga de él de manera random
		unsigned char ActiveColCount = 0;
		unsigned char ChosenColumn;
		// Veo que aliens estan vivos
		for (unsigned char Columns = 0; Columns < NUM_ALIEN_COLUMNS; Columns++) {
			for (signed char Row = 2; Row >= 0; Row--)  {
				if (Alien[Columns][Row].Ord.Status == ACTIVE) {
					ActiveCols[ActiveColCount] = Columns;
					ActiveColCount++;
					break;
				}
			}
		}

		if (ActiveColCount > 0) {
			// Elijo una columna random
			ChosenColumn = my_random(ActiveColCount);

			for (signed char Row = 2; Row >= 0; Row--)  {
				if (Alien[ActiveCols[ChosenColumn]][Row].Ord.Status == ACTIVE) {
					int bombX = Alien[ActiveCols[ChosenColumn]][Row].Ord.X + (int)(AlienWidth[Row] / 2);
					bombX = (bombX - 2) + my_random(4);			//Se agrega más random a la posicion de donde caen

					if (bombX >= 0 && bombX + 2 < 128) {
						int bombY = Alien[ActiveCols[ChosenColumn]][Row].Ord.Y + 4;

						if (bombY >= 0 && bombY <= 64) {
							AlienBomb[BombIdx].Status = ACTIVE;
							AlienBomb[BombIdx].X = bombX;
							AlienBomb[BombIdx].Y = bombY;
							break;
						}
					}
				}
			}
		}
	}
}
void PlayerControl()  {
	uint8_t rightButtonState = digitalRead(RIGHT_BUT);
	uint8_t leftButtonState = digitalRead(LEFT_BUT);
	uint8_t fireButtonState = digitalRead(FIRE_BUT);
	//Chequeo de pulsación de botón
	if((rightButtonState==0)&&(Player.Ord.X+PLAYER_X_MOVE_AMOUNT<SCREEN_WIDTH-TANKGFX_WIDTH))
	Player.Ord.X+=PLAYER_X_MOVE_AMOUNT;
	if((leftButtonState==0)&&(Player.Ord.X-PLAYER_X_MOVE_AMOUNT>0))
	Player.Ord.X-=PLAYER_X_MOVE_AMOUNT;
	if((fireButtonState==0)&&(Missile.Status!=ACTIVE)) // Se creará el misil si el jugador no tiró ya un misil en pantalla
	{
		Missile.X=Player.Ord.X+(TANKGFX_WIDTH/2);
		Missile.Y=PLAYER_Y_START;
		Missile.Status=ACTIVE;
	}
}
void MissileControl()
{
	//Se actualiza el movimiento en Y del misil si está activo
	if(Missile.Status==ACTIVE)
	{
		Missile.Y-=MISSILE_SPEED;
		if(Missile.Y + MISSILE_HEIGHT < 0 || Missile.X < 0 || Missile.X + MISSILE_WIDTH > SCREEN_WIDTH)       // If off top of screen destroy so can be used again
		Missile.Status=DESTROYED;
	}
}
void CheckCollisions()
{
	//Contiene todos los chequeos de colisión
	MissileAndAlienCollisions();
	MotherShipCollisions();
	BombCollisions();
}
void MissileAndAlienCollisions()
{
	//Para cada alien se revisa la colisión si el alien está activo
	for(int across=0;across<NUM_ALIEN_COLUMNS;across++)
	{
		for(int down=0;down<NUM_ALIEN_ROWS;down++)
		{
			if(Alien[across][down].Ord.Status==ACTIVE)
			{
				if(Missile.Status==ACTIVE)
				{
					if(Collision(Missile,MISSILE_WIDTH,MISSILE_HEIGHT,Alien[across][down].Ord,AlienWidth[down],INVADER_HEIGHT))
					{
						// Colisión con misil
						Alien[across][down].Ord.Status=EXPLODING;
						Missile.Status=DESTROYED;
						Player.Score+=GetScoreForAlien(down); //Lo convierto a Cadena de caracteres
						utoa(Player.Score,ScoreStr,10);
						Player.AliensDestroyed++;
						Player.AlienSpeed=((1-(Player.AliensDestroyed/(float)TOTAL_ALIENS))*INVADERS_SPEED);
						// Aumento la velocidad para los ultimos aliens
						if(Player.AliensDestroyed==TOTAL_ALIENS-7){
							if(AlienXMoveAmount>0)
							AlienXMoveAmount=ALIEN_X_MOVE_AMOUNT*5;
							else
						AlienXMoveAmount=-(ALIEN_X_MOVE_AMOUNT*5);}
						// El ultimo irá más rapido
						if(Player.AliensDestroyed==TOTAL_ALIENS-1){
							if(AlienXMoveAmount>0)
							AlienXMoveAmount=ALIEN_X_MOVE_AMOUNT*10;
							else
						AlienXMoveAmount=-(ALIEN_X_MOVE_AMOUNT*10);}
						if(Player.AliensDestroyed==TOTAL_ALIENS){
							int chkDestroyedAliens;
							for(int i=0;i<NUM_ALIEN_COLUMNS;i++){
								for (int j=0; j<NUM_ALIEN_ROWS;j++)
								{
									if(Alien[i][j].Ord.Status==ACTIVE)
									chkDestroyedAliens=1;
									else
									chkDestroyedAliens=0;
								}
							}
							//Si todos los aliens fueron destruidos paso de nivel
							if (chkDestroyedAliens==0)
							NextLevel(&Player);
						}
					}
				}
				if(Alien[across][down].Ord.Status==ACTIVE)      // Si algun aien está activo
				{
					// Colision con tanque de jugador
					if(Collision(Player.Ord,TANKGFX_WIDTH,TANKGFX_HEIGHT,Alien[across][down].Ord,AlienWidth[down],INVADER_HEIGHT))
					PlayerHit();
					// Colision con margen de pantalla
					if(Alien[across][down].Ord.Y+8>SCREEN_HEIGHT)
					PlayerHit();
					for (int j=0;j<NUM_BASES;j++)
					{
						if(Base[j].Status==ACTIVE || Base[j].Status==ONE_HIT || Base[j].Status==TWO_HIT || Base[j].Status==THREE_HIT){
							if(Collision(Base[j],BASE_WIDTH,BASE_HEIGHT,Alien[across][down].Ord,AlienWidth[down],INVADER_HEIGHT))
							Base[j].Status++;
						}
					}
				}
			}
		}
	}
	for (int j=0;j<NUM_BASES;j++)
	{
		if(Missile.Status==ACTIVE){ //Colisión con misil desactiva el misil si está activa la base
			if(Base[j].Status==ACTIVE || Base[j].Status==ONE_HIT || Base[j].Status==TWO_HIT || Base[j].Status==THREE_HIT){
				if(Collision(Missile,MISSILE_WIDTH,MISSILE_HEIGHT,Base[j],BASE_WIDTH,BASE_HEIGHT))
				Missile.Status=DESTROYED;
			}
		}
	}
}
void MotherShipCollisions()
{
	//Colisión entre Misil y Mothership
	if((Missile.Status==ACTIVE)&&(MotherShip.Ord.Status==ACTIVE))
	{
		if(Collision(Missile,MISSILE_WIDTH,MISSILE_HEIGHT,MotherShip.Ord,MOTHERSHIP_WIDTH,MOTHERSHIP_HEIGHT))
		{
			MotherShip.Ord.Status=EXPLODING;
			MotherShip.ExplosionGfxCounter=EXPLOSION_GFX_TIME;
			Missile.Status=DESTROYED;
			//Genero el puntaje de manera random
			MotherShipBonus=my_random(4); // numero random entre 0 y 3
			switch(MotherShipBonus)
			{
				case 0:
				MotherShipBonus=50;
				break;
				case 1:
				MotherShipBonus=100;
				break;
				case 2:
				MotherShipBonus=150;
				break;
				case 3:
				MotherShipBonus=300;
				break;
			}
			utoa(MotherShipBonus,MotherShipBonusStr, 10); //paso el score de mothership a cadena de caracteres
			Player.Score+=MotherShipBonus;
			utoa(Player.Score,ScoreStr,10);					//paso el score a cadena de carac.
			MotherShipBonusXPos=MotherShip.Ord.X;
			if(MotherShipBonusXPos>100)                   
			MotherShipBonusXPos=100;
			if(MotherShipBonusXPos<0)                   
			MotherShipBonusXPos=0;
			MotherShipBonusCounter=DISPLAY_MOTHERSHIP_BONUS_TIME;
		}
	}
}
void BombCollisions()
{
	//Colisión de bombas
	for(int i=0;i<MAXBOMBS;i++)
	{
		if(AlienBomb[i].Status==ACTIVE) //Solo si están activas
		{
			if(AlienBomb[i].Y>SCREEN_HEIGHT)             // Veo si se fueron de la pantalla
			AlienBomb[i].Status=DESTROYED;
			else
			{
				// Colisión con misil
				if(Collision(AlienBomb[i],BOMB_WIDTH,BOMB_HEIGHT,Missile,MISSILE_WIDTH,MISSILE_HEIGHT))
				{
					// Se destuyen ambos
					AlienBomb[i].Status=EXPLODING;
					Missile.Status=DESTROYED;
				}
				else
				{
					// Colision con jugador
					if(Collision(AlienBomb[i],BOMB_WIDTH,BOMB_HEIGHT,Player.Ord,TANKGFX_WIDTH,TANKGFX_HEIGHT))
					{
						PlayerHit(); //se restará una vida
						AlienBomb[i].Status=DESTROYED;
					}
					else{
						for (int j=0;j<NUM_BASES;j++)
						{
							//Colision con base protectora
							if (Collision(AlienBomb[i],BOMB_WIDTH,BOMB_HEIGHT,Base[j],BASE_WIDTH,BASE_HEIGHT))
							{
								if(Base[j].Status==ACTIVE || Base[j].Status==ONE_HIT || Base[j].Status==TWO_HIT || Base[j].Status==THREE_HIT){
									Base[j].Status++;
								AlienBomb[i].Status=DESTROYED;}
							}
						}
					}
				}
			}
		}
	}
}
void PlayerHit()  {
	//Actualiza los datos del jugador si fue impactado por bomba
	Player.Ord.Status=EXPLODING;
	Player.ExplosionGfxCounter=PLAYER_EXPLOSION_TIME;
	Missile.Status=DESTROYED;
}
void LoseLife()  {
	//Actualiza los datos de jugador cuando ya fue destruido
	Player.Lives--;
	if(Player.Lives>0)  {
		DisplayPlayerAndLives(&Player);
		// Se limpian las bombas de aliens
		for(int i=0;i<MAXBOMBS;i++)  {
			AlienBomb[i].Status=DESTROYED;
			AlienBomb[i].Y=0;
		}
		// Se vuelve a activar al jugador
		Player.Ord.Status=ACTIVE;
		Player.Ord.X=PLAYER_X_START;
	}
	else  {
		//Si se quedó sin vidas va a GameOver
		GameOver();
	}
}
void GameOver()  {
	segs=0; // Establece el valor del contador a 0 (no del Timer)
	GameInPlay=false;	//Cambia al estado de pantalla de inicio
	inactivo=false;		// Chequea inactivo en falso
	SSD1306_ClearScreen();
	SSD1306_DrawStringCenter("Player 1",0);
	SSD1306_DrawStringCenter("Game Over",16);
	SSD1306_DrawStringCenter("Score    ",32);
	SSD1306_UpdTxtPosition();
	SSD1306_DrawString(ScoreStr);
	if(Player.Score>HiScore) //Si hubo HighScore se pone un apantalla de felicitaciones
	{
		SSD1306_DrawStringCenter("NUEVO HIGH SCORE",48);
		SSD1306_DrawStringCenter("FELICITACIONES",56);
	}
	SSD1306_UpdateScreen(addr);
	if(Player.Score>HiScore){
		HiScore=Player.Score;
		eeprom_update_word((uint16_t*)0, HiScore); //si se superó el Highscore guardo en la posicion 0 de la EEPROM el score
	}
	_delay_ms(3000);
	Pausa=false;									// Fuerzo a que no haa pausa en pantalla de game over
}
void NextLevel(PlayerStruct *Player)  {
	// Destuye cualquier alien bomb
	int YStart;
	for(int i=0;i<MAXBOMBS;i++){
	AlienBomb[i].Status=DESTROYED;}
	AnimationFrame=false;
	Player->Level++;																			//Aumento el nivel
	YStart=((Player->Level-1) % LEVEL_TO_RESET_TO_START_HEIGHT)*AMOUNT_TO_DROP_BY_PER_LEVEL;	//bajo la posición Y de inicio de los aliens
	InitAliens(YStart);																			//Inicializo aliens y bases
	InitBases();
	AlienXMoveAmount=ALIEN_X_MOVE_AMOUNT;														
	Player->Ord.X=PLAYER_X_START;																//inicializo Jugador en el medio
	Player->AlienSpeed=INVADERS_SPEED;															// Reseteo la velocidad de los aliens
	Player->AliensDestroyed=0;																	// y el numero de aliens muertos ya que es un nuevo nivel
	MotherShip.Ord.X=0;
	MotherShip.Ord.Status=DESTROYED;
	Missile.Status=DESTROYED;
	DisplayPlayerAndLives(Player);																//Pantalla de notificación de nivel, score y vidas
}
void DisplayPlayerAndLives(PlayerStruct *Player)  {
	//Pantalla de notificación de nivel, vidas y score
	SSD1306_ClearScreen();
	SSD1306_DrawStringCenter("Player 1",0);
	SSD1306_DrawStringCenter("Score    ",16);
	SSD1306_UpdTxtPosition();
	utoa(Player->Score,ScoreStr,10);
	SSD1306_DrawString(ScoreStr);
	SSD1306_DrawStringCenter("Lives  ",32);
	SSD1306_UpdTxtPosition();
	utoa(Player->Lives,LivesStr,10);
	SSD1306_DrawString(LivesStr);
	SSD1306_DrawStringCenter("Level  ",40);
	SSD1306_UpdTxtPosition();
	utoa(Player->Level,LevelStr,10);
	SSD1306_DrawString(LevelStr);
	SSD1306_UpdateScreen(addr);
	_delay_ms(3000);
	Player->Ord.X=PLAYER_X_START;
	Pausa=false;						//fuerzo a que no se acceda a pausa en esta pantalla
}


//Funciones de Calculo
int32_t my_random(int32_t max) {
	if (max == 0) return 0;  // Evita la división por cero
	return rand() % max;	// Da un numero random entre 0 y el número max - 1
}
bool Collision(GameObjectStruct Obj1,unsigned char Width1,unsigned char Height1,GameObjectStruct Obj2,unsigned char Width2,unsigned char Height2)
{
	return ((Obj1.X+Width1>Obj2.X)&(Obj1.X<Obj2.X+Width2)&(Obj1.Y+Height1>Obj2.Y)&(Obj1.Y<Obj2.Y+Height2)); //Devuelve uno solo si hay colisión
}
uint8_t GetScoreForAlien(int RowNumber)
{
	// Determina el Puntaje del alien destruido según la fila
	switch (RowNumber)
	{
		case 0:return 30;
		case 1:return 20;
		case 2:return 10;
		default: return 0;
	}
}
int RightMostPos()  {
	//Calcula la posición del alien más a la derecha
	int Largest = 0;
	for (int Down = 0; Down < NUM_ALIEN_ROWS; Down++) {
		for (int Across = NUM_ALIEN_COLUMNS - 1; Across >= 0; Across--) {
			if (Alien[Across][Down].Ord.Status == ACTIVE) {
				int RightPos = Alien[Across][Down].Ord.X + AlienWidth[Down];
				if (RightPos > Largest) {
					Largest = RightPos;
				}
			}
		}
	}
	return Largest;
}
int LeftMostPos()  {
	//Calcula la posición del alien más a la izquierda
	int Smallest = SCREEN_WIDTH;
	for (int Down = 0; Down < NUM_ALIEN_ROWS; Down++) {
		for (int Across = 0; Across < NUM_ALIEN_COLUMNS; Across++) {
			if (Alien[Across][Down].Ord.Status == ACTIVE) {
				int LeftPos = Alien[Across][Down].Ord.X;
				if (LeftPos < Smallest) {
					Smallest = LeftPos;
				}
			}
		}
	}
	return Smallest;
}

//Funciones de I/O de la consola
uint8_t digitalRead(uint8_t pin) {
	//Lectura del pin (botón) con algoritmo antirebote
	uint8_t contEstabilidad = 0;
	uint8_t ultimoEstado = (PIND & (1 << pin)) ? 1 : 0;
	uint8_t estadoActual;

	while (contEstabilidad < DEBOUNCE_COUNT) {
		_delay_us(1);									// Pequeño retardo de 1 microsegundo entre lecturas
		estadoActual = (PIND & (1 << pin)) ? 1 : 0;
		
		if (estadoActual == ultimoEstado) {
			contEstabilidad++;
			} 
		else {
			contEstabilidad = 0;						 // Reinicia el contador si el estado cambia
			ultimoEstado = estadoActual;
		}
	}
	
	return estadoActual;
}
//Funcion de Impresión
void Animation(void){
	int i;
	SSD1306_ClearScreen ();
	if(MotherShipBonusCounter>0)
	{
		//Impresión del puntaje por Mothership
		SSD1306_SetPosition(MotherShipBonusXPos,0);
		SSD1306_DrawString(MotherShipBonusStr);
		MotherShipBonusCounter--;
	}
	else
	{
		//Impresion de vidas y puntaje del jugador
		SSD1306_SetPosition(0,0);
		SSD1306_DrawString(ScoreStr);
		SSD1306_SetPosition(SCREEN_WIDTH-7,0);
		utoa(Player.Lives,LivesStr,10);
		SSD1306_DrawString(LivesStr);
	}
	//Impresión de bombas
	//Se dibujan las bombas antes que los aiens ya que estos las deben superponer
	for (i = 0; i < MAXBOMBS; i++) {
		if (AlienBomb[i].Status == ACTIVE) {
			// Verificar que las coordenadas están dentro del rango del display
			if (AlienBomb[i].X >= 0 && AlienBomb[i].X+2 < 128 && AlienBomb[i].Y >= 0 && AlienBomb[i].Y+4 < 64) {
				SSD1306_Bitmap(AlienBomb[i].X, AlienBomb[i].Y, AlienBombGfx);
			}
			} else { //Si el estado es destruido muerstro su explosión
			if (AlienBomb[i].Status == EXPLODING && AlienBomb[i].X - 4 >= 0) {
				// Verificar que las coordenadas están dentro del rango del display para la explosión
				if (AlienBomb[i].X - 4 >= 0 && AlienBomb[i].X - 4 + 13 < 128 && AlienBomb[i].Y >= 0 && AlienBomb[i].Y + 8 <= 64) {
					SSD1306_Bitmap(AlienBomb[i].X - 4, AlienBomb[i].Y, ExplosionGfx);
				}
				// Asegurarse de que en la siguiente actualización la bomba desaparezca
				AlienBomb[i].Status = DESTROYED;
			}
		}
	}

	//Impresión de aliens
	for(int across=0;across<NUM_ALIEN_COLUMNS;across++)
	{
		for(int down=0;down<NUM_ALIEN_ROWS;down++)
		{
			if(Alien[across][down].Ord.Status==ACTIVE){ //Si están vivos se elije según el frame
				switch(down)  {
					case 0:
					if(AnimationFrame)
					SSD1306_Bitmap(Alien[across][down].Ord.X, Alien[across][down].Ord.Y,  InvaderTopGfx);
					else
					SSD1306_Bitmap(Alien[across][down].Ord.X, Alien[across][down].Ord.Y,  InvaderTopGfxDead);
					break;
					case 1:
					if(AnimationFrame)
					SSD1306_Bitmap(Alien[across][down].Ord.X, Alien[across][down].Ord.Y,  InvaderMiddleGfx);
					else
					SSD1306_Bitmap(Alien[across][down].Ord.X, Alien[across][down].Ord.Y,  InvaderMiddleGfxDead);
					break;
					default:
					if(AnimationFrame)
					SSD1306_Bitmap(Alien[across][down].Ord.X, Alien[across][down].Ord.Y,  InvaderBottomGfx);
					else
					SSD1306_Bitmap(Alien[across][down].Ord.X, Alien[across][down].Ord.Y,  InvaderBottomGfxDead);
				}
			}
			else  {// Si están explotando
				if(Alien[across][down].Ord.Status==EXPLODING){
					Alien[across][down].ExplosionGfxCounter--;
					if(Alien[across][down].ExplosionGfxCounter>0)  {
						SSD1306_Bitmap(Alien[across][down].Ord.X, Alien[across][down].Ord.Y,  ExplosionGfx);
					}
					else //Si se termino el contador se destruyen
					Alien[across][down].Ord.Status=DESTROYED;
				}
			}
		}
	}
	
	// Impresión del jugador
	if (Player.Ord.Status==ACTIVE && Player.Ord.X >= 0 && Player.Ord.X <= SCREEN_WIDTH - TANKGFX_WIDTH) //Si está activo y dentro de la pantalla
	SSD1306_Bitmap(Player.Ord.X, Player.Ord.Y,  TankGfx);
	else {
		if(Player.Ord.Status==EXPLODING) //Si está explotando
		{
			for(i=0;i<TANKGFX_WIDTH;i+=2)  {
				SSD1306_Bitmap(Player.Ord.X+i, Player.Ord.Y,  ExplosionGfx);
			}
			Player.ExplosionGfxCounter--;
			if(Player.ExplosionGfxCounter==0)
			{
				Player.Ord.Status=DESTROYED;		//Si ya explotó se destruye y se pasa a restar la vida
				LoseLife();
			}
		}
	}
	
	//Impresión del misil solo si está vivo
	if(Missile.Status==ACTIVE && Missile.X >= 0 && Missile.X <= SCREEN_WIDTH - MISSILE_WIDTH){
	SSD1306_Bitmap(Missile.X, Missile.Y,  MissileGfx);}
	
	//Impresión de la MotherShip
	if(MotherShip.Ord.Status==ACTIVE) //Si está viva
	SSD1306_Bitmap(MotherShip.Ord.X, MotherShip.Ord.Y,  MotherShipGfx);
	else
	{
		if(MotherShip.Ord.Status==EXPLODING) //Si está explotando
		{
			for(i=0;i<MOTHERSHIP_WIDTH;i+=2)  {
				SSD1306_Bitmap(MotherShip.Ord.X+i, MotherShip.Ord.Y,  ExplosionGfx);
			}
			MotherShip.ExplosionGfxCounter--;
			if(MotherShip.ExplosionGfxCounter==0)  { //Si ya explotó, se destruye
				MotherShip.Ord.Status=DESTROYED;
			}
		}
	}
	
	//Impresión de Bases protectoras
	for(int j=0;j<NUM_BASES;j++)
	{
		switch(Base[j].Status)  { //Según si les impactó 1,2 o 3 disparos
			case 0:
			SSD1306_Bitmap(Base[j].X, Base[j].Y, BaseGfx);
			break;
			case 1:
			SSD1306_Bitmap(Base[j].X, Base[j].Y, BaseGfx2);
			break;
			case 2:
			SSD1306_Bitmap(Base[j].X, Base[j].Y, BaseGfx3);
			break;
			case 3:
			SSD1306_Bitmap(Base[j].X, Base[j].Y, BaseGfx4);
			break;
			case 4:
			SSD1306_Bitmap(Base[j].X, Base[j].Y, BaseGfx5);
			break;
		}
	}
	//Se actualiza la pantalla con todos los comandos enviados
	SSD1306_UpdateScreen (addr);
}

// Configuración del Timer1 para interrupciones cada 1 segundo
void setupTimer1() {
	//Calculo de comparación para 1 segundo
	uint16_t comparacion = (F_CPU/PRESCALER) -1;

	TCCR1B |= (1 << WGM12); // Modo CTC
	TCCR1B |= (1 << CS12) | (1 << CS10); // Prescaler de 1024
	OCR1A = comparacion;		//Valor de comparación cargado al registro de comparación del timer A
}
// seteo de interrupcion externa
void setup_interrupt() {
	// Configura INT0 para interrupción en flanco descendente
	EICRA |= (1 << ISC01); // Flanco descendente
	EIMSK |= (1 << INT0); // Habilita la interrupción INT0
	
	sei();					//Activa las interrupciones globales
	set_sleep_mode(SLEEP_MODE_PWR_DOWN); //Setea el modo sleep en bajo consumo o power down
	sleep_enable();	//Activa la habilitación al modo sleep cuando sea llamado
}