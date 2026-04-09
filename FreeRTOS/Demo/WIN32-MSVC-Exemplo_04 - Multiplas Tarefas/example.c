/*
 * Nome do Estudante: Leonardo Marques
 * Curso: Bacharelado em Ciência da Computação
 * Disciplina: Sistemas Operacionais (SOCPS)
 */

#include <stdio.h> 
#include <stdlib.h>
#include <time.h>
#include "FreeRTOS.h"
#include "task.h"
#include "basic_io.h"

 /* Prototipos das tres tarefas (Req. b) */
void vTaskBatimentos(void* pvParameters);
void vTaskSaturacao(void* pvParameters);
void vTaskTemperatura(void* pvParameters);

/* --------------------------------------------------------------------------
 * 1. Tarefa de Batimentos Cardiacos (Req. a)
 * -------------------------------------------------------------------------- */
void vTaskBatimentos(void* pvParameters)
{
	char* pcNome = (char*)pvParameters; /* Recupera o parametro string (Req. g) */
	int batimentos; char msg[100];

	for (;; )
	{
		batimentos = 20 + (rand() % 121); /* Gera valor entre 20 e 140 (Req. d, e) */

		vPrintString("\n\x1b[36m=============================================\x1b[0m\n");

		/* Gera alertas caso os limites sejam ultrapassados (Req. i) */
		if (batimentos < 50)      sprintf(msg, "\x1b[31m[!] ALERTA (alto < 50) | %s\x1b[0m", pcNome);
		else if (batimentos > 90) sprintf(msg, "\x1b[31m[!] ALERTA (alto > 90) | %s\x1b[0m", pcNome);
		else                      sprintf(msg, "\x1b[32m[OK] Normal            | %s\x1b[0m", pcNome);

		vPrintStringAndNumber(msg, batimentos); /* Saida no console (Req. h) */

		vTaskDelay(1000); /* Delay de 1 segundo (Req. j) */
	}

	vTaskDelete(NULL); /* Exclusao explicita (Req. k) */
}

/* --------------------------------------------------------------------------
 * 2. Tarefa de Saturacao de Oxigenio (Req. a)
 * -------------------------------------------------------------------------- */
void vTaskSaturacao(void* pvParameters)
{
	char* pcNome = (char*)pvParameters;
	int saturacao; char msg[100];

	for (;; )
	{
		saturacao = 80 + (rand() % 21); /* Gera valor entre 80 e 100 (Req. d, e) */

		if (saturacao < 90) sprintf(msg, "\x1b[33m[!] ALERTA (baixa)     | %s\x1b[0m", pcNome);
		else                sprintf(msg, "\x1b[32m[OK] Normal            | %s\x1b[0m", pcNome);

		vPrintStringAndNumber(msg, saturacao);

		vTaskDelay(1000); /* Delay de 1 segundo (Req. j) */
	}

	vTaskDelete(NULL); /* Exclusao explicita (Req. k) */
}

/* --------------------------------------------------------------------------
 * 3. Tarefa de Temperatura (Req. a)
 * -------------------------------------------------------------------------- */
void vTaskTemperatura(void* pvParameters)
{
	char* pcNome = (char*)pvParameters;
	int temperatura; char msg[100];

	for (;; )
	{
		temperatura = 34 + (rand() % 8); /* Gera valor entre 34 e 41 (Req. d, e) */

		if (temperatura < 35)      sprintf(msg, "\x1b[34m[!] ALERTA (hipotermia)| %s\x1b[0m", pcNome);
		else if (temperatura > 37) sprintf(msg, "\x1b[31m[!] ALERTA (febre)     | %s\x1b[0m", pcNome);
		else                       sprintf(msg, "\x1b[32m[OK] Normal            | %s\x1b[0m", pcNome);

		vPrintStringAndNumber(msg, temperatura);

		vTaskDelay(1000); /* Delay de 1 segundo (Req. j) */
	}

	vTaskDelete(NULL); /* Exclusao explicita (Req. k) */
}

/* --------------------------------------------------------------------------
 * Funcao Principal (Req. c)
 * -------------------------------------------------------------------------- */
int main_(void)
{
	srand(time(NULL)); /* Inicia semente para a funcao rand() */

	/* Criacao das tarefas com a mesma prioridade (Req. f) e passagem de strings (Req. g) */
	xTaskCreate(vTaskBatimentos, "Task Batimentos", 1000, (void*)"Batimentos:", 1, NULL);
	xTaskCreate(vTaskSaturacao, "Task Saturacao", 1000, (void*)"Saturacao: ", 1, NULL);
	xTaskCreate(vTaskTemperatura, "Task Temperatura", 1000, (void*)"Temperatura:", 1, NULL);

	vTaskStartScheduler(); /* Inicia o escalonador do SO */

	for (;; );
	return 0;
}