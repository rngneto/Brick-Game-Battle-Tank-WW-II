#ifndef DESENHA_CUBO_H
#define DESENHA_CUBO_H

void desenhaCubo(float x, float y, float z, float tamanho, float R, float G, float B)
{
	// Habilita o teste de profundidade para garantir que o cubo seja desenhado corretamente
	glEnable(GL_DEPTH_TEST);

	// Desenha o cubo
	glPushMatrix();
	glTranslatef(x, y, z);
	glScalef(tamanho, tamanho, tamanho);

	glColor3f(R, G, B);
	glBegin(GL_QUADS);

	// Face frontal
	glVertex3f(-0.5, -0.5,  0.5);
	glVertex3f( 0.5, -0.5,  0.5);
	glVertex3f( 0.5,  0.5,  0.5);
	glVertex3f(-0.5,  0.5,  0.5);

	// Face traseira
	glVertex3f(-0.5, -0.5, -0.5);
	glVertex3f(-0.5,  0.5, -0.5);
	glVertex3f( 0.5,  0.5, -0.5);
	glVertex3f( 0.5, -0.5, -0.5);

	// Face esquerda
	glVertex3f(-0.5, -0.5, -0.5);
	glVertex3f(-0.5, -0.5,  0.5);
	glVertex3f(-0.5,  0.5,  0.5);
	glVertex3f(-0.5,  0.5, -0.5);

	// Face direita
	glVertex3f( 0.5, -0.5, -0.5);
	glVertex3f( 0.5,  0.5, -0.5);
	glVertex3f( 0.5,  0.5,  0.5);
	glVertex3f( 0.5, -0.5,  0.5);

	// Face superior
	glVertex3f(-0.5,  0.5, -0.5);
	glVertex3f(-0.5,  0.5,  0.5);
	glVertex3f( 0.5,  0.5,  0.5);
	glVertex3f( 0.5,  0.5, -0.5);

	// Face inferior
	glVertex3f(-0.5, -0.5, -0.5);
	glVertex3f( 0.5, -0.5, -0.5);
	glVertex3f( 0.5, -0.5,  0.5);
	glVertex3f(-0.5, -0.5,  0.5);

	glEnd();

	// Desenha o contorno do cubo
	glColor3f(0.0, 0.0, 0.0); // Cor do contorno (preto)
	glPolygonMode(GL_FRONT_AND_BACK, GL_LINE); // Muda para modo de linha
	glLineWidth(2.5); // Largura da linha do contorno

	glBegin(GL_LINES);
	// Face frontal
	glVertex3f(-0.5, -0.5,  0.5);
	glVertex3f( 0.5, -0.5,  0.5);

	glVertex3f( 0.5, -0.5,  0.5);
	glVertex3f( 0.5,  0.5,  0.5);

	glVertex3f( 0.5,  0.5,  0.5);
	glVertex3f(-0.5,  0.5,  0.5);

	glVertex3f(-0.5,  0.5,  0.5);
	glVertex3f(-0.5, -0.5,  0.5);

	// Face traseira
	glVertex3f(-0.5, -0.5, -0.5);
	glVertex3f( 0.5, -0.5, -0.5);

	glVertex3f( 0.5, -0.5, -0.5);
	glVertex3f( 0.5,  0.5, -0.5);

	glVertex3f( 0.5,  0.5, -0.5);
	glVertex3f(-0.5,  0.5, -0.5);

	glVertex3f(-0.5,  0.5, -0.5);
	glVertex3f(-0.5, -0.5, -0.5);

	// Face esquerda
	glVertex3f(-0.5, -0.5, -0.5);
	glVertex3f(-0.5, -0.5,  0.5);

	glVertex3f(-0.5, -0.5,  0.5);
	glVertex3f(-0.5,  0.5,  0.5);

	glVertex3f(-0.5,  0.5,  0.5);
	glVertex3f(-0.5,  0.5, -0.5);

	glVertex3f(-0.5,  0.5, -0.5);
	glVertex3f(-0.5, -0.5, -0.5);

	// Face direita
	glVertex3f( 0.5, -0.5, -0.5);
	glVertex3f( 0.5, -0.5,  0.5);

	glVertex3f( 0.5, -0.5,  0.5);
	glVertex3f( 0.5,  0.5,  0.5);

	glVertex3f( 0.5,  0.5,  0.5);
	glVertex3f( 0.5,  0.5, -0.5);

	glVertex3f( 0.5,  0.5, -0.5);
	glVertex3f( 0.5, -0.5, -0.5);

	// Face superior
	glVertex3f(-0.5,  0.5, -0.5);
	glVertex3f(-0.5,  0.5,  0.5);

	glVertex3f(-0.5,  0.5,  0.5);
	glVertex3f( 0.5,  0.5,  0.5);

	glVertex3f( 0.5,  0.5,  0.5);
	glVertex3f( 0.5,  0.5, -0.5);

	glVertex3f( 0.5,  0.5, -0.5);
	glVertex3f(-0.5,  0.5, -0.5);

	// Face inferior
	glVertex3f(-0.5, -0.5, -0.5);
	glVertex3f(-0.5, -0.5,  0.5);

	glVertex3f(-0.5, -0.5,  0.5);
	glVertex3f( 0.5, -0.5,  0.5);

	glVertex3f( 0.5, -0.5,  0.5);
	glVertex3f( 0.5, -0.5, -0.5);

	glVertex3f( 0.5, -0.5, -0.5);
	glVertex3f(-0.5, -0.5, -0.5);
	glEnd();

	// Restaura o modo de desenho e a largura da linha
	glPolygonMode(GL_FRONT_AND_BACK, GL_FILL); // Volta ao modo de preenchimento
	glLineWidth(1.0); // Largura padrão da linha

	glPopMatrix();
}

#endif // DESENHA_CUBO_H
