/*
 * Computacao Grafica
 * Codigo Exemplo: Renderizacao de Modelo 3D Complexo e Animacoes
 * Autor: Prof. Laurindo de Sousa Britto Neto
 */

/* Inclui o arquivo header com a textura */
#include "glm.h"
#include "glut_text.h"
#include <cstdio>
#include <cmath>
#include <map>
#include "textura.h"

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

/*
 * Declaracao de constantes e variaveis
 */
#define ESC 27 // ASCII para a tecla ESC
#define SPACE 32 // ASCII para a tecla de ESPACO
#define MAX_FPS 70 // Maximo de Frames Por Segundo (FPS) desejado
#define FPS 60 // FPS desejado atualmente
#define KEYFRAME_RATE 3 // taxa de repeticoes do keyframe da animacao nos quadros da video
#define POSY -1.04  //posicao do modelo 3D no eixo y
#define CAMZ 5.0    //posicao da camera no eixo z

//Terceira janela
int width3 = 512;
int height3 = 188;
int window3PosX = 900; // Posição X inicial da janela
int window3PosY = 600; // Posição Y inicial da janela

int isFullscreen3 = 1; // Flag para controlar o estado da tela cheia

int fps_desejado = FPS / 2; // variavel para alterar os frames por segundo desejado
int fps = 0; //contador de frames por segundo
float reshape_ratio = 1.0; // Manter proporcional a projecao

//Enumeracoes com as direcoes do Objeto 3D em relacao a camera para realizar movimentacoes
enum direcao_acam {frente, tras, esquerda, direita};
int direcao = frente;

//Enumearacao com os identificadores das animacoes
enum animation_ids {Board, Board2, Board3, tankbr, tankJ, tankA, tankI};
int animation_id = Board; //Indica a animacao a ser desenhada atualmente
int animation_id2 = tankbr; //Indica a animacao a ser desenhada atualmente

int current_animation = Board; // Salva qual e a animacao atual
bool is_jumping = false;

GLManimation * animation = NULL;   //Ponteiro usado no armazenamento de uma animacao
map <int, GLManimation *> animations; //Mapeamento dos identificadores com as animacoes
int keyframe = 0; // numero do modelo 3D (keyframe) da animacao que sera desenhado no momento
int keyframe_rate = KEYFRAME_RATE; // alterar a taxa de repeticoes do keyframe na reproducao da animacao
int count_rate = -1; //Conta a quantidade de repeticoes do keyframe ate atingir a taxa keyframe_rate
int frames_playing = 0; //Conta a quantidade de quadros enquanto reproduz uma mesma animacao ate troca-la
int faces2 = 0, vertices2 = 0; //Numero de faces e vertices do objeto 3D

float graus = 15.0, deslocamento = 0.2; //incrementos do angulo de graus e do deslocamento
float scale = 0.97; // fator de escala proporcional em todos os eixos do modelo 3D
float rotx = 0.0, roty = 0.0, rotz = 0.0; // angulo de graus do modelo 3D no eixo x, y e z
float posx = 1.2, posy = POSY, posz = -1.0; // deslocamento do modelo 3D no eixo x, y e z
float R = 1.0, G = 1.0, B = 1.0; //Cores do desenho controladas pelo glColor (inicial: cor branca)
float camx = 0.0, camy = 10.0, camz = CAMZ; // posicao da camera no eixo x, y e z
float cam_rotx = 0.0, cam_roty = 0.0; // angulo de graus da camera no eixo x e y
float cam_up = 1.0; //direcao do vetor para cima da camera

bool use_perspective = true; // Determina se usa projecao perspectiva ou ortografica
bool use_gouraud = true; // Determina o uso de Gouraud ou Flat shading
bool use_texture = true; // Determina o uso de texturas
bool use_color_material = false; // Determina o uso da glColor como parametro do material
bool use_depth_test = true; // Determina o uso ou não do Z-buffering
bool use_light = true; // Determina se liga ou desliga a luz
bool render_solid = true; // Determina se renderiza o objeto solido ou em wireframe
bool is_tankbr = false; // Determina se a animacao esta tocando ou em pausa

GLint apply_texture = GL_DECAL; //Determina como a textura sera aplicada no objeto
std::string apply_texture_name = "Decal"; //Nome da fucao que sera usada para aplicar a textura no objeto

/*
 *  Definicao dos parametros do modelo de iluminacao
 */
GLfloat light_pos[] = { -2.0, 2.0, 2.0, 0.0};
GLfloat light_Ka[] = {0.4, 0.4, 0.4, 0.0};
GLfloat light_Kd[] = {1.0, 1.0, 1.0, 0.0};
GLfloat light_Ks[] = {1.0, 1.0, 1.0, 0.0};

/*
 *  Definicao dos parametros do material para o modelo de iluminacao
 *  Parametros para material amarelado, cor de latao (Brass)
 */
GLfloat material_Ka[] = {0.33, 0.22, 0.03, 1.00};
GLfloat material_Kd[] = {0.78, 0.57, 0.11, 1.00};
GLfloat material_Ks[] = {0.99, 0.94, 0.81, 1.00};
GLfloat material_Ke[] = {0.00, 0.00, 0.00, 0.00};
GLfloat material_Se = 28;

/*
 * Declaracoes antecipadas (forward) das funcoes (assinaturas)
 */
void init_glut();
void reshape3(int w, int h);
void display3(void);
void drawAnimation(int type, GLuint mode);
void drawFloor(GLuint mode);
void playAnimation(int id);
void computeFPS(int keyframe_rate);
void timer(int value);
void keyPlayAnimation(int id);
void keyboard3(unsigned char key, int x, int y);
void keyboard_special(int key, int x, int y);

/*
 * Configura alternar modo tela inteira
 */
void toggleFullscreen3()
{
	if (isFullscreen3)
	{
		// Se a janela está atualmente em tela cheia, vai para ao modo janela
		glutReshapeWindow(width3, height3);
		glutPositionWindow(window3PosX, window3PosY);
		isFullscreen3 = 0;
	}
	else
	{
		// Se a janela está atualmente em modo janela, vai para o modo tela cheia
		width3 = glutGet(GLUT_WINDOW_WIDTH);
		height3 = glutGet(GLUT_WINDOW_HEIGHT);
		window3PosX = glutGet(GLUT_WINDOW_X);
		window3PosY = glutGet(GLUT_WINDOW_Y);
		glutFullScreen();
		isFullscreen3 = 1;
	}
}

/*
 * Configura terceira janela
 */

void initThirdWindow()
{
	// inicia o GLUT e alguns parametros do OpenGL
	init_glut();

	// funcao de controle do GLUT
	glutMainLoop();
}

/*
 * Funcao para inicializacao do GLUT e de alguns parametros do OpenGL
 */
void init_glut()
{
	// Inicia o display usando RGB, double-buffering e Z-buffering
	glutInitDisplayMode(GLUT_RGB | GLUT_DOUBLE | GLUT_DEPTH);

	// Define as funcoes de callback
	glutKeyboardFunc(keyboard3);
	glutDisplayFunc(display3);
	glutReshapeFunc(reshape3);
	glutSpecialFunc(keyboard_special);
	glutTimerFunc(1000 / fps_desejado, timer, 0); //(mseg, timer, value)

	/*
	 *  Ativacao dos parametros do modelo de iluminacao para a Luz 0
	 */
	glLightfv(GL_LIGHT0, GL_POSITION, light_pos);
	glLightfv(GL_LIGHT0, GL_AMBIENT, light_Ka);
	glLightfv(GL_LIGHT0, GL_DIFFUSE, light_Kd);
	glLightfv(GL_LIGHT0, GL_SPECULAR, light_Ks);

	/*
	 *  Ativacao dos parametros do material para uso do modelo de iluminacao
	 *  Para usar este material a iluminacao (GL_LIGHTING) deve estar ativa
	 *  e a cor do material (GL_COLOR_MATERIAL) desativada
	 */
	glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT, material_Ka);
	glMaterialfv(GL_FRONT_AND_BACK, GL_DIFFUSE, material_Kd);
	glMaterialfv(GL_FRONT_AND_BACK, GL_SPECULAR, material_Ks);
	glMaterialfv(GL_FRONT_AND_BACK, GL_EMISSION, material_Ke);
	glMaterialf(GL_FRONT_AND_BACK, GL_SHININESS, material_Se);

	glEnable(GL_LIGHTING); // Ativa o modelo de iluminacao
	glEnable(GL_LIGHT0); // Ativa a Luz 0. O OpenGL suporta pelo menos 8 pontos de luz.

	/*
	 *  Configurando o OpenGL para o uso de Texturas
	 */
	//Define como a textura sera aplicada ao objeto
	glTexEnvi(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, apply_texture);

	//Ativa a visualizacao de texturas 2D (Texturizacao 2D)
	glEnable(GL_TEXTURE_2D);

	// Ativa o modelo de sombreamento de "Gouraud" (Smooth
	glShadeModel(GL_SMOOTH);

	// Ativa o Back-face Culling
	glEnable(GL_CULL_FACE);
	glCullFace(GL_BACK);

	// Ativa o z-buffering, de modo a remover as superficies escondidas
	glEnable(GL_DEPTH_TEST);
	glDepthFunc(GL_LESS);

	//Define a cor de fundo (branco)
	glClearColor(1.0, 1.0, 1.0, 1.0);
	
	animation = glmLoadAnimation("assets/models/tankbr/Tank.obj", tankbr, 1);
	animation->name = "Tanque Brasil";
	animations[tankbr] = animation;
	printf("-BR ");
	
	animation = glmLoadAnimation("assets/models/tankA/tankA.obj", tankA, 1);
	animation->name = "Tanque Alemanha";
	animations[tankA] = animation;
	printf("-GERMANY ");
	
	animation = glmLoadAnimation("assets/models/tankI/tankI.obj", tankI, 1);
	animation->name = "Tanque Italia";
	animations[tankI] = animation;
	printf("-ITALY ");
	
	animation = glmLoadAnimation("assets/models/tankJ/tankJ.obj", tankJ, 1);
	animation->name = "Tanque Japão";
	animations[tankJ] = animation;
	printf("-JAPAN ");
	
	printf("-DONE!!\n");
}

/*
 * Processa o reshape da janela
 */
void reshape3(int w, int h)
{
	// muda para o modo GL_PROJECTION e reinicia a projecao
	glMatrixMode (GL_PROJECTION);
	glLoadIdentity();

	// define a zona da janela onde se vai desenhar
	glViewport (10, 0, (GLsizei) w, (GLsizei) h);

	//Define a projecao perspectiva
	reshape_ratio = (float)w / (float)h;
	width3 = w;
	height3 = h;

	if(use_perspective)
	{
		gluPerspective(30, reshape_ratio, 1.0, 15.0);
	}
	else
	{
		float ratioh = 1.34, ratiow = reshape_ratio * ratioh;
		glOrtho (-ratiow, ratiow, -ratioh, ratioh, 1.0 , 15.0);
	}

	// muda para o modo GL_MODELVIEW para preparar o desenho
	glMatrixMode (GL_MODELVIEW);
}

/*
 * Funcao para controlar o display
 */
void display3(void)
{

	// Computa a taxa  de desenho de frames por segundo
	computeFPS(keyframe_rate); // Incrementa o keyframe da animacao a ser desenhado

	// Apaga o video e o depth buffer, e reinicia a matriz
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
	glLoadIdentity();

	// Translada a camera no eixo Z se distanciando do objeto
	gluLookAt(camx, camy, camz, 0.0, 0.0, 0.0, 0.0, cam_up, 0.0);

	// Ativa/Desativa a Texturizacao 2D (Visualizacao de Texturas 2D)
	if(use_texture) glEnable(GL_TEXTURE_2D);
	else glDisable(GL_TEXTURE_2D);

	// Liga/Desliga a luz
	if(use_light) glEnable(GL_LIGHTING);
	else glDisable(GL_LIGHTING);

	//Define se desenha usando sombreamento Gouraud ou Flat
	GLuint mode;
	if(use_gouraud) mode = (GLM_SMOOTH | GLM_TEXTURE);
	else mode = (GLM_FLAT  | GLM_TEXTURE);

	//Define a cor dos objetos da animacao
	glColor3f(R, G, B);

	glPushMatrix();
	glScaled(scale, scale, scale);
	glTranslated (posx, posy, posz);
	glRotated (rotx, 1.0f, 0.0f, 0.0f);
	glRotated (roty, 0.0f, 1.0f, 0.0f);
	glRotated (rotz, 0.0f, 0.0f, 1.0f);
	drawAnimation(animation_id2, mode);
	glPopMatrix();

	//drawFloor(mode); //Desenha o chao

	// Translada a camera no eixo Z se distanciando do objeto
	glLoadIdentity();
	gluLookAt(0.0, 0.0, 5.0, 0.0, 0.0, 0.0, 0.0, 1.0, 0.0);

	// Desenhando textos na janela GLUT
	glDisable(GL_TEXTURE_2D); //Desativa a Texturizacao 2D para desenhar o texto
	glDisable(GL_LIGHTING); // Desliga a Luz para desenhar o texto
	glColor3f(0.0, 0.0, 0.0); // seleciona a cor preta para o texto
	std::string cor = (R && G && B) ? "White" : (B) ? "Blue" : (G) ? "Green" : "Red";
	std::string luz = (use_light) ? "On" : "Off";
	std::string dep = (use_depth_test) ? "On" : "Off";
	std::string sha = (use_gouraud) ? "Smooth" : "Flat";
	std::string mat = (use_color_material) ? "On" : "Off";
	std::string tex = (use_texture) ? "On" : "Off";
	std::string ren = (render_solid) ? "Solid" : "Wired";
	std::string pro = (use_perspective) ? "Persp" : "Ortho";
	float x = -reshape_ratio - 0.45;
	draw_text_stroke(x , 1.25, "(ESC)EXIT (</>)FPS: " + to_string(fps) + " ANIMACAO: " + animations[animation_id2]->name);
	draw_text_stroke(x , 1.15, "(R)RESET (W/S)ROTX (A/D)ROTY (F1)PROJ: " + pro + " (F) ALTERNA TELA INTEIRA.");
	draw_text_stroke(x , 1.05, "(F2)RENDER: " + ren + " (F3)C.MAT: " + mat + " (F4)COLOR: " + cor + " (F5)SHADE: " + sha);
	draw_text_stroke(x , 0.95, "(F6)DEPTH: " + dep + " (F7)LIGHT: " + luz + " (F8)TEX: " + tex + " (F9)APPLY: " + apply_texture_name);
	draw_text_stroke(x , 0.85, "(B): BRASIL (G): ALEMANHA (I): ITALIA (J): JAPAO");


	// Troca os buffers, mostrando o que acabou de ser desenhado
	glutSwapBuffers();
}

/*
 * Coloca para reproduzir a animacao identificada
 */
void playAnimation(int id)
{
	keyframe = 0; // atribui o modelo 3D (keyframe) zero da animacao selecionada para ser desenhado
	frames_playing = 1; // reinicia a contagem de frames da reproducao da mesma animacao
	count_rate = 0; // Reinicia o contador de repeticoes do mesmo keyframe
	animation_id = id; // ativa a animacao com o identificador id
	current_animation = animation_id; // salva qual e a animacao atual
}

/*
 * Computa a quantidade de frames por segundo da animacao
 * Baseado no FPS e de acordo com o keyframe_rate, incrementa o keyframe da animacao a ser desenhado
 */
void computeFPS(int keyframe_rate)
{
	static GLuint frames = 0;       //Conta os frames em 1000 milissegundos, computando o FPS
	static GLuint clock;            // em milissegudos
	static GLuint next_clock = 0;   // em milissegudos

	count_rate++;
	frames_playing++;
	frames++;
	clock = glutGet(GLUT_ELAPSED_TIME); //Número de milissegundos desde a chamada a glutInit()

	if(!is_tankbr)  // Verifica se a animacao esta em pausa
	{
		if(count_rate == keyframe_rate)  // Ao atigir a taxa de keyframes
		{
			keyframe++; // incrementa o keyframe atual
			count_rate = 0; // reinicia o contador da taxa de keyframes
		}

		//Verifica se foi alterada a animacacao atual e reinicia os contadores para a nova animacao
		else if(current_animation != animation_id) playAnimation(animation_id);
	}

	if (clock < next_clock ) return;
	fps = frames; // guarda o número de frames por segundo
	// Evita o reinicio da contagem dos frames na primeira iteracao
	if(next_clock != 0) frames = 0;//Reinicia a contagem dos frames a cada 1000 milissegundos
	next_clock = clock + 1000; //A cada 1000 milissegundos = 1 segundo
}

void drawAnimation(int id, GLuint mode)
{
	glmDrawAnimation(animations[id], keyframe, mode);
}

void drawFloor(GLuint mode)
{
	if(mode & GLM_SMOOTH) glEnable(GL_SMOOTH);
	else glEnable(GL_FLAT);
	glDisable(GL_TEXTURE_2D);
	for(int x = -15; x <= 15; x++ )
	{
		for (int z = -15; z <= 1; z++)
		{
			glPushMatrix();
			glTranslatef(x, 0, z);
			glBegin(GL_TRIANGLES);
			glNormal3f( 0.0, -1.0,  0.0);
			glVertex3f( 0.5, -1.0, -0.5);
			if(mode & GLM_SMOOTH) glNormal3f(0.0, -1.0, 0.0);
			glVertex3f(-0.5, -1.0, -0.5);
			if(mode & GLM_SMOOTH) glNormal3f(0.0, 1.0, 0.0);
			glVertex3f( 0.5, -1.0,  0.5);

			glNormal3f(0.0, 1.0, 0.0);
			glVertex3f(-0.5, -1.0,  0.5);
			if(mode & GLM_SMOOTH)glNormal3f(0.0, 1.0, 0.0);
			glVertex3f( 0.5, -1.0,  0.5);
			if(mode & GLM_SMOOTH) glNormal3f(0.0, -1.0,  0.0);
			glVertex3f(-0.5, -1.0, -0.5);
			glEnd();
			glPopMatrix();
		}
	}
	glEnable(GL_TEXTURE_2D);
}

/*
 * Funcao utilizada para a animacao com temporizador
 */
void timer(int value)
{
	glutTimerFunc(1000 / (fps_desejado), timer, 0);
	glutPostRedisplay(); // Manda redesenhar a tela em cada frame
}

/*
 * Reproduz uma animacao acionada por uma tecla
 */
void keyPlayAnimation(int id)
{
	frames_playing = 0;
	animation_id = id;

}

/*
 * Controle das teclas comuns
 */
void keyboard3(unsigned char key, int x, int y)
{
	switch(key)
	{
	
	//Tank do Brasil
	case 'b':
	case 'B':
		is_tankbr = !is_tankbr;
		animation_id2 = tankbr;
		keyframe = 0;
		break;
	
	//Tank da Alemanha
	case 'g':
	case 'G':
		is_tankbr = !is_tankbr;
		animation_id2 = tankA;
		keyframe = 0;
		break;
	
	//Tank da Itália
	case 'i':
	case 'I':
		is_tankbr = !is_tankbr;
		animation_id2 = tankI;
		keyframe = 0;
		break;
	
	//Tank do Japão
	case 'j':
	case 'J':
		is_tankbr = !is_tankbr;
		animation_id2= tankJ;
		keyframe = 0;
		break;	
			
	case 'd':
	case 'D': //Rotaciona a camera em torno do eixo Y no sentido anti-horario
		float radianos;
		cam_roty += graus;
		if (cam_roty >= 360.0) cam_roty = 0.0;
		radianos = (cam_roty * M_PI) / 180.0;
		camx = 0.0;
		camz = CAMZ;
		camx =  camx * cosf(radianos) + camz * sinf(radianos);
		camz =  - camx * sinf(radianos) + camz * cosf(radianos) ;
		break;
	case 'a':
	case 'A': //Rotaciona a camera em torno do eixo Y no sentido horario
		cam_roty -= graus;
		if (cam_roty <= -360.0) cam_roty = 0.0;
		radianos = (cam_roty * M_PI) / 180.0;
		camx = 0.0;
		camz = CAMZ;
		camx =    camx * cosf(radianos) + camz * sinf(radianos);
		camz =  - camx * sinf(radianos) + camz * cosf(radianos);
		break;
	case 'w':
	case 'W': //Rotaciona a camera em torno do eixo X no sentido anti-horatio
		if (cam_rotx >= 360.0) cam_rotx = 0.0;
		cam_rotx += graus;
		if (cam_rotx >= 52.0 && cam_rotx < 309.0) cam_up = -1.0;
		else cam_up = 1.0;
		radianos = (cam_rotx * M_PI) / 180.0;
		camy = 0.0;
		camz = CAMZ;
		camy =  camy * cosf(radianos) - camz * sinf(radianos);
		camz =  camy * sinf(radianos) + camz * cosf(radianos);
		break;
	case 's':
	case 'S': //Rotaciona a camera em torno do eixo X no sentido horatio
		if (cam_rotx <= 0.0) cam_rotx = 360.0;
		cam_rotx -= graus;
		if (cam_rotx >= 52.0 && cam_rotx < 309.0) cam_up = -1.0;
		else cam_up = 1.0;
		radianos = (cam_rotx * M_PI) / 180.0;
		camy = 0.0;
		camz = CAMZ;
		camy =  camy * cosf(radianos) - camz * sinf(radianos);
		camz =  camy * sinf(radianos) + camz * cosf(radianos);
		break;
	case 'r':
	case 'R': //Reseta as posicoes da camera e do objeto para os parametroz iniciais
		cam_rotx -= 0.0;
		cam_roty -= 0.0;
		camx = 0.0;
		camy =  0.0;
		camz = CAMZ;
		posx = 0.0;
		posy = POSY;
		posz = 0.0;
		rotx = 0.0;
		roty =  0.0;
		rotz = 0.0;
		break;

	case 'f':
	case 'F': //Janela em tela inteira
		toggleFullscreen3();

		// Tecle < ou > para alterar o FPS desejado
	case ',':
	case '<':
		if(fps_desejado > 1) fps_desejado -= 1;
		break;
	case '.':
	case '>':
		if(fps_desejado * 2 < MAX_FPS) fps_desejado += 1;
		break;
	case ESC:
		exit(EXIT_SUCCESS);
		break; // Tecle ESC para sair do programa
	}
}

/*
 * Atualiza a direcao do personagem
 */
void update_direcao()
{
	if(roty ==  0.0 || roty == 360.0)
	{
		direcao = frente;
		roty = 0.0;
	}
	if(roty == 180.0 || roty == -180.0)
	{
		direcao = tras;
		roty = 180.0;
	}
	if(roty ==  90.0) direcao = direita;
	if(roty == -90.0 || roty == 270.0) direcao = esquerda;
}

/*
 * Controle das teclas especiais (Cursores, F1 a F12, etc...)
 */
void keyboard_special(int key, int x, int y)
{
	switch(key)
	{
	case GLUT_KEY_F1: //Seleciona a projecao perspectiva ou ortografica
		use_perspective = (use_perspective) ? false : true;
		reshape3(width3, height3);
		break;
	case GLUT_KEY_F2: //Seleciona rederizacao solida ou em wireframe
		if (render_solid) glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);
		else glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
		render_solid = !render_solid;
		break;
	case GLUT_KEY_F3: //Liga/desliga o color material
		if (use_color_material)
		{
			glDisable(GL_COLOR_MATERIAL);

			//Redefine os parametros do material para os valores iniciais, que estavam rastreando o glColor
			glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT, material_Ka);
			glMaterialfv(GL_FRONT_AND_BACK, GL_DIFFUSE, material_Kd);
			glMaterialfv(GL_FRONT_AND_BACK, GL_SPECULAR, material_Ks);
			glMaterialfv(GL_FRONT_AND_BACK, GL_EMISSION, material_Ke);
			glMaterialf(GL_FRONT_AND_BACK, GL_SHININESS, material_Se);
		}
		else glEnable(GL_COLOR_MATERIAL);
		use_color_material = !use_color_material;
		break;

	case GLUT_KEY_F4: //Alterar a cor de desenho
		if (R && G && B)
		{
			R = 0.0;    //Muda a cor para azul
			G = 0.0;
			B = 1.0;
		}
		else if(B)
		{
			R = 0.0;    //Muda a cor para verde
			G = 1.0;
			B = 0.0;
		}
		else if (G)
		{
			R = 1.0;    //Muda a cor para vermelho
			G = 0.0;
			B = 0.0;
		}
		else
		{
			R = 1.0;    //Muda a cor para branco
			G = 1.0;
			B = 1.0;
		}
		break;

	case GLUT_KEY_F5:
		use_gouraud = !use_gouraud;
		break; //Liga/desliga o gouraud shading

	case GLUT_KEY_F6: //Liga/desliga o Z-buffering
		if (use_depth_test) glDisable(GL_DEPTH_TEST);
		else glEnable(GL_DEPTH_TEST);
		use_depth_test = !use_depth_test;
		break;

	case GLUT_KEY_F7:
		use_light = !use_light;
		break; //Liga/desliga a luz

	case GLUT_KEY_F8:
		use_texture = !use_texture;
		break; //Liga/desliga a visualizacao da textura

	case GLUT_KEY_F9: //Troca como a textura sera aplicada no objeto
		switch (apply_texture)
		{
		case GL_ADD:
			apply_texture = GL_DECAL;
			apply_texture_name = "Decal";
			break;
		case GL_MODULATE:
			apply_texture = GL_BLEND;
			apply_texture_name = "Blend";
			break;
		case GL_BLEND:
			apply_texture = GL_ADD;
			apply_texture_name = "Add";
			break;
		case GL_DECAL:
			apply_texture = GL_MODULATE;
			apply_texture_name = "Modulate";
			break;
		}
		glTexEnvi(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, apply_texture);
		break;

	}
}
