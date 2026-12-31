# MouseGesto

Programa em C para macOS que devolve a função de voltar e avançar página à faixa azul sensível ao toque de um mouse ergonômico da Microsoft.

O receptor usado no desenvolvimento é o Microsoft 2.4GHz Transceiver v8.0, com fabricante `0x045e` e produto `0x07b2`. Ao deslizar o dedo sobre a faixa, o mouse envia os usos HID 548 e 549 da página 12. O programa traduz esses sinais para `Command + [` e `Command + ]`, que são os atalhos de voltar e avançar usados por navegadores no macOS.

## Instalação

```sh
./instalar.sh
```

O instalador compila o programa, monta o aplicativo `MouseGesto.app`, coloca o aplicativo em `/Applications`, instala o agente de abertura automática no início da sessão e abre o programa.

O programa, por si só, escuta a faixa azul e envia os atalhos. Entretanto, o macOS exige que a pessoa autorize o `MouseGesto.app` em **Ajustes do Sistema > Privacidade e Segurança > Monitoramento de Entrada** e em **Controle de Dispositivos e Acesso a Dados**. Sem essas autorizações, o sistema impede o programa de ouvir o mouse e de enviar os atalhos.

## Compilação para teste

```sh
make
./mouse-gesto
```

## Autor

Nelson Leme de Almeida Junior, com auxílio de Muse.
