#include <GL/glut.h>
#include <cmath>
#include <vector>
#include <string>
#include <iostream>
#include <iomanip>
using namespace std;

// Porcentajes de cada sector (pueden ser flotantes y hasta 10 valores)
vector<float> porcentajes = { 100.0f, 10.0f };

// Colores para cada sector (en RGB, valores de 0.0 a 1.0)
// Se escogieron colores suaves (pasteles) para que no sean chillones
vector<vector<float>> colores = {
{0.7f, 0.8f, 1.0f}, // Azul pastel
{1.0f, 0.8f, 0.6f}, // Naranja pastel
{1.0f, 1.0f, 0.6f}, // Amarillo pastel
{0.7f, 1.0f, 0.7f}, // Verde pastel
{1.0f, 0.7f, 0.9f}, // Rosa pastel
{0.8f, 0.7f, 1.0f}, // Morado pastel
{0.6f, 1.0f, 0.9f}, // Aqua pastel
{1.0f, 0.9f, 0.7f}, // Beige
{0.9f, 0.7f, 0.7f}, // Rojo pastel
{0.7f, 0.9f, 0.7f}  // Verde suave extra
};

// Centro y radio del pastel (se dibuja en el origen)
float centroX = 0.0f, centroY = 0.0f; 
float radio = 0.8f; // tamaño del pastel

// Función para escribir texto en pantalla
void dibujarTexto(float x, float y, const char* texto) {
	glRasterPos2f(x, y); // posición donde empieza el texto
	while (*texto) { // recorre cada carácter de la cadena
		glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18, *texto);
		texto++; // avanza al siguiente carácter
	}
}

// Función para dibujar un sector del pastel
void dibujarSector(float angInicio, float angBarrido, const vector<float>& color) {
	glColor3f(color[0], color[1], color[2]);  // asignamos color al sector
	
	glBegin(GL_TRIANGLE_FAN);
	glVertex2f(centroX, centroY); // primer vértice = centro del pastel
	
	// Recorremos desde el ángulo inicial hasta el ángulo final del sector
	for (float a = angInicio; a <= angInicio + angBarrido; a += 0.2f) {
		float rad = a * M_PI / 180.0f; // convertimos el ángulo a radianes
		float x = centroX + cos(rad) * radio; // coordenada X en el borde del círculo
		float y = centroY + sin(rad) * radio; // coordenada Y en el borde del círculo
		glVertex2f(x, y); // agregamos vértice al abanico
	}
	
	glEnd(); // cerramos la figura
}

// ----------------------
// Función principal de dibujo (Display)
// ----------------------
void mostrar() {
	glClear(GL_COLOR_BUFFER_BIT); // limpiar la ventana
	
	// 1. Sumar los porcentajes para verificar que sean exactamente 100
	float suma = 0.0f;
	for (float p : porcentajes) suma += p;
	
	// Si la suma no es 100, mostramos un error en rojo
	if (suma != 100.0f) {
		glColor3f(1.0, 0.0, 0.0); // rojo
		dibujarTexto(-0.4f, 0.0f, "ERROR: porcentajes distintos de 100%");
		glFlush();
		return;
	}
	
	// 2. Dibujar cada sector
	float angInicio = 0.0f; // el primer sector empieza en 0 grados
	
	for (size_t i = 0; i < porcentajes.size(); i++) {
		// Convertimos porcentaje en grados (ej: 25% ? 90°)
		float angBarrido = (porcentajes[i] / 100.0f) * 360.0f; 
		
		// Dibujamos el sector con el color correspondiente
		dibujarSector(angInicio, angBarrido, colores[i % colores.size()]);
		
		// ---- Cálculo de la posición del texto (porcentaje afuera del sector) ----
		float angMedio = angInicio + angBarrido / 2.0f; // ángulo medio del sector
		float rad = angMedio * M_PI / 180.0f; // pasamos a radianes
		float tx = centroX + cos(rad) * (radio * 1.2f); // X un poco afuera del borde
		float ty = centroY + sin(rad) * (radio * 1.2f); // Y un poco afuera del borde
		
		// ---- Mostrar el texto con el valor del porcentaje ----
		char texto[20];
		sprintf(texto, "%.1f%%", porcentajes[i]); // formateamos a 1 decimal
		glColor3f(0.0, 0.0, 0.0); // negro para el texto
		dibujarTexto(tx, ty, texto);
		
		// Avanzamos el ángulo de inicio para el siguiente sector
		angInicio += angBarrido;
	}
	
	glFlush();
}

// Programa principal
int main(int argc, char** argv) {
	glutInit(&argc, argv); // inicializar GLUT
	glutInitDisplayMode(GLUT_SINGLE | GLUT_RGB); // un solo buffer y colores RGB
	glutInitWindowSize(1000, 1000); // tamaño de ventana
	glutCreateWindow("Grafica de Pastel"); // título de la ventana
	
	glClearColor(1.0, 1.0, 1.0, 1.0);
	gluOrtho2D(-1.0, 1.0, -1.0, 1.0);
	
	glutDisplayFunc(mostrar);
	glutMainLoop();
	return 0;
}
