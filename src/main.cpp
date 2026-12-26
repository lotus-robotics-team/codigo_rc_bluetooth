// Arquivo principal do projeto

#include "sistema/externos.hpp"
#include "eletronica/config.hpp"
#include "locomocao.hpp"
#include "bluetooth.hpp"
#include "macros.hpp"
#include "parametros/chihiro.hpp"
#include "parametros/hockey.hpp"

#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

extern "C" void app_main(void) {
   Controle::init(); // Inicializa o mutex da classe estática do controle

   /*Hardwares/periféricos internos */
   Sistema::initFlashNVS(); // Inicializa a memória flash não volátil

   /* Hardwares/periféricos externos */
   led.begin();            // Inicializa o LED da placa
   motorDireito.begin();   // Inicializa o MCPWM do motor direito
   motorEsquerdo.begin();  // Inicializa o MCPWM do motor esquerdo

   Bluetooth::init(); // Inicializa o bluetooth e cria a task do bluetooth

   // Variáveis para debouncings
   bool estadoArmadoAnterior = false;
   Debouncing<> debounceToretto, debounceAgressivo, debounceInverterDireito, debounceInverterEsquerdo;

   while (true) {
      Estados comando = Controle::getEstados();

      // Lógica para ocorrer quando há troca de estado do robô (armado ou desarmado) para evitar poluir o ciclo do loop
      if (comando.roboArmado != estadoArmadoAnterior) {
         if (comando.roboArmado) {
            Controle::mudarCor(160, 32, 240);
         }

         else {
            Controle::mudarCor(0, 255, 0);
            Controle::vibrar(100, 80);
         }

         estadoArmadoAnterior = comando.roboArmado;
      }

      if (comando.roboArmado && !Controle::semSinal()) {
         if (std::abs(comando.velocidadeAngular) > Controle::DEADZONE || std::abs(comando.velocidadeLinear) > Controle::DEADZONE) {
            Locomocao::mixagem(comando.velocidadeLinear, comando.velocidadeAngular, Parametros::percentualVelocidade);
         }

         /* COMANDOS DE COMBO DE BOTÕES */

         else if (comando.zigZagAntiHorario) {
            Macros::zigZagAntiHorario();
         }

         else if (comando.zigZagHorario) {
            Macros::zigZagHorario();
         }

         /* COMANDO DE UM BOTÃO SÓ */

         else if (comando.fullFrente > Controle::DEADZONE) {
            Macros::fullFrente(comando.fullFrente);
         }

         else {
            Locomocao::pararRobo();
         }

         if (debounceInverterDireito.apertado(comando.inverterMotorDireito)) {
            motorDireito.setInversao(!motorDireito.getInversao());
         }

         if (debounceInverterEsquerdo.apertado(comando.inverterMotorEsquerdo)) {
            motorEsquerdo.setInversao(!motorEsquerdo.getInversao());
         }

         if (debounceAgressivo.apertado(comando.modoAgressivo)) {
            if (Parametros::percentualVelocidade == Parametros::velocidadePadrao) {
               Parametros::percentualVelocidade = Parametros::velocidadeAgressiva;
               Controle::vibrar(150, 200);
            }

            else {
               Parametros::percentualVelocidade = Parametros::velocidadePadrao;
               Controle::vibrar(300, 200);
            }
         }

         if (debounceToretto.apertado(comando.modoToretto)) {
            if (Parametros::percentualVelocidade == Parametros::velocidadePadrao) {
               Parametros::percentualVelocidade = Parametros::velocidadeToretto;
               Controle::vibrar(150, 200);
            }

            else {
               Parametros::percentualVelocidade = Parametros::velocidadePadrao;
               Controle::vibrar(300, 200);
            }
         }
      }

      else {
         Locomocao::pararRobo();
      }

      Controle::esperarPacote(); // Espera até chegar um pacote ou até 10ms (limite para failsafe) -- Respiro da thread
   }
}