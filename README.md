# Trabalho Avaliativo - Estrutura de Dados 2026/2 UFSCar
  *Integrantes do Grupo:*
 - Thomaz Menezes Soares, RA: 857024
 - Raquel Mendonça Cardoso, RA: 856572
 - Rafael Mendes Gonçalves, RA: 858827
 - Eduardo Tanaka Klososki, RA: 847160

<br>


*Descrição:*\
&emsp;&emsp;O Projeto consiste na criação e elaboração de um Player de Música, onde se é possível reproduzir músicas a partir de arquivos de áudio, organizá-las em playlists, e consultar as músicas previamente tocadas e as futuramente na lista. Todo o gerenciamento das funções préviamente descritas é feito a partir de estruturas de dados, sendo utilizados _vetores dinâmicos_, _listas duplamente encadeadas, circulares e com sentinela_, _pilhas_ e _deques_ em seu funcionamento.

<br>

*A interface inicial consiste em:*
 - Tocar todas as músicas
 - Criar Playlists
 - Acessar a lista de Playlists
 - Consultar o Histórico de Reprodução
 - Acessar a Fila de Reprodução

<br>

*Instruções de Compilação e Execução:*\

*NO WINDOWS*\
 Para compilar e executar o Player de Música, é necessário ter um compilador GCC (MinGW no Windows) e a biblioteca raylib instalada no ambiente.


Pré-requisitos

Certifique-se de que todos os arquivos do projeto estão na mesma pasta, com os nomes originais:

main.c

ui.c e ui.h

vector_playlists.c e vector_playlists.h

list_music.c e list_music.h

deque_reproducao.c e deque_reproducao.h

pilha_historico.c e pilha_historico.h

(Opcional: mantenha os arquivos de áudio .mp3 referenciados no catálogo da main.c na mesma pasta para reproduzir o som; caso contrário, a interface gráfica abrirá normalmente, apenas sem áudio.)

Compilação (Windows / PowerShell)

Abra o terminal na pasta do projeto e execute o comando abaixo (as flags da raylib devem vir sempre no final, depois dos arquivos .c):

PowerShell:

gcc main.c ui.c vector_playlists.c list_music.c deque_reproducao.c pilha_historico.c -o player.exe -lraylib -lopengl32 -lgdi32 -lwinmm

Se a raylib estiver instalada em um diretório específico (como C:\raylib), informe os caminhos de inclusão (-I) e da biblioteca (-L) ou o arquivo libraylib.a diretamente:

gcc main.c ui.c vector_playlists.c list_music.c deque_reproducao.c pilha_historico.c -o player.exe -IC:\raylib\raylib\src C:\raylib\raylib\src\libraylib.a -lopengl32 -lgdi32 -lwinmm

(Caso o compilador padrão apresente erro de undefined reference, utilize o GCC que acompanha o instalador da raylib, geralmente em C:\raylib\w64devkit\bin\gcc.exe.)

Execução

Após a compilação gerar o executável player.exe sem erros, inicie o programa com:

.\player.exe

A janela gráfica do player será aberta com o painel de playlists à esquerda, os controles de reprodução ao centro e a fila/histórico à direita. 

<br>
<br>
<br>

*NO LINUX*
1. *Instale o compilador e o raylib* (caso ainda não tenha):
   * *Ubuntu / Debian:*
     bash
     sudo apt update
     sudo apt install build-essential libraylib-dev
     
   * *Arch Linux:*
     bash
     sudo pacman -S base-devel raylib
     
   * *Fedora:*
     bash
     sudo dnf install gcc make raylib-devel
     

2. *Organize os arquivos na mesma pasta* (main.c, ui.c, ui.h, vector_playlists.c, vector_playlists.h, list_music.c, list_music.h, deque_reproducao.c, deque_reproducao.h, pilha_historico.c, pilha_historico.h e o Makefile) e crie uma pasta assets/ com os arquivos de áudio correspondentes aos nomes definidos no catalogo.

3. *Compile e execute:*
   * Compilar:
     bash
     make
     
   * Compilar e rodar direto:
     bash
     make run
     
   * Limpar os arquivos .o e o executável gerado:
     bash
     make clean


  
<br>
  

*A documentação completa desse Projeto está disponível em:* [/docs](docs/) \
&emsp;&emsp;Ela inclui os diagramas das Estruturas de Dados que compõem o Projeto, a descrição de cada módulo, as análises de complexidade e o Relatório Final com a conclusão.
  
  
*Histórico de desenvolvimento:*\
&emsp;&emsp;O desenvolvimento pode ser acompanhado pelo histórico de commits e pelas issues/pull requests deste repositório.

  
  
