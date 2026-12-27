// Arquivo principal do projeto

#include "sistema/externos.hpp"
#include "eletronica/config.hpp"
#include "locomocao.hpp"
#include "bluetooth.hpp"
#include "macros.hpp"
#include "comunicacao/modo_config.hpp"
#include "comunicacao/tabela_parametros.hpp"

extern "C" void app_main(void) {
   Controle::init(); // Inicializa o mutex da classe estática do controle

   /*Hardwares/periféricos internos */
   Sistema::initFlashNVS(); // Inicializa a memória flash não volátil
   Parametros::carregar(); // Aplica os parâmetros salvos pelo aplicativo, se houver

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

      ModoConfig::atualizar(comando); // PS + Share e pedidos do aplicativo

      // Lógica para ocorrer quando há troca de estado do robô (armado ou desarmado) para evitar poluir o ciclo do loop
      if (comando.roboArmado != estadoArmadoAnterior) {
         if (comando.roboArmado) {
            if (ModoConfig::ativo()) Controle::mudarCor(0, 0, 255); // Laranja para armado no modo config
            else Controle::mudarCor(160, 32, 240);                  // Roxo para armado no modo partida
         }

         else {
            if (ModoConfig::ativo()) Controle::mudarCor(255, 255, 0); // Amarelo para desarmado no modo config
            else Controle::mudarCor(0, 255, 0);                       // Verde para desarmado no modo partida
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

      ModoConfig::salvarDadosTelemetria(comando); // Telemetria para o aplicativo

      Controle::esperarPacote(); // Espera até chegar um pacote ou até 10ms (limite para failsafe) -- Respiro da thread
   }
}