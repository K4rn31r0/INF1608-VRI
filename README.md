# Projeto: Visualização Volumétrica

INF1608 Análise Numérica 2026.2

### Descrição

Este é um programa que realiza renderização volumétrica por traçado de raio em C, sem fazer uso de bibliotecas externas de renderização ou integração. Lê um arquivo de CT scan (256 x 256 x 99) e gera uma imagem grayscale simples no formato PGM (P2).

Para cada pixel, é lançado um raio paralelo a um dos eixos principais (X, Y, Z) e calculada a Integral de Renderização Volumétrica (VRI):

$$ 
\int_0^L \tau(d(s)) e^{-\int_0^s \tau(d(t))\,dt}\,ds 
$$

A integral é avaliada usando o método numérico da Regra de Simpson com passo constante (não adaptativa). A densidade $d$ vem de uma interpolação tri-linear no espaço normalizado [0, 1]³ e $\tau$ é uma função de transferência linear (`LinearTF`) com um limiar (threshold). Antes do limiar, $\tau(d) = 0$; e depois do limiar, $\tau(d)$ cresce como uma rampa com certa inclinação (slope). Exemplo de $\tau$ com threshold 0.3 e slope 0.05:

$$
\tau(d(t)) =
\begin{cases}
0.0, & \text{se } d(t) \lt 0.3 \\
0.05(d(t) - 0.3), & \text{se } d(t) \geq 0.3
\end{cases}
$$

### Estrutura dos arquivos

Para ajudar com desenvolvimento paralelo, o projeto foi dividido em diferentes módulos, cada um com sua responsabilidade.

```
bin/                arquivos binários (executáveis gerados, e o volume de input) 
    head-8bit.raw   dados volumétricos do CT scan (crânio)
docs/               diretório para documentação
    relatorio.typ   relatório do projeto na linguagem do Typst
src/                diretório de código fonte
    test/           diretório com testes de cada módulo (test_*.c)
    image.[c|h]     alocação de memória e escrita em arquivo da imagem PGM 
    integrate.[c|h] Simpson, função de transferência, e cálculo da VRI 
    render.[c|h]    ray casting e preenchimento dos pixels da imagem PGM
    volume.[c|h]    carga do volume e interpolação tri-linear
    main.c          CLI do programa; parsing de opções e argumentos
Makefile            arquivo de regras para o make
CONTRATO.md         divisão de responsabilidades dos módulos, guidelines gerais
README.md           você está aqui :)
```

### Compilar

Requer o `gcc` e o `make`.

- `make` ou `make all` &rarr; gera executável principal `bin/vri`
- `make test` &rarr; compila e roda testes dos módulos
- `make clean` &rarr; remove `bin/vri` e diretório `build/`

### Executar

``` 
vri [OPTIONS] <input_file> <output_file>
```

| Opção | Descrição | Default |
|---|---|---|
| `-a, --axis <x\|y\|z>` | Eixo da direção dos raios | `x` |
| `-n, --n-steps <n>` | Subintervalos da integral de Simpson  | `2` |
| `-W, --width <w>` | Largura da imagem de saída, em pixels | `256` |
| `-H, --height <h>` | Altura da imagem de saída, em pixels | `256` |
| `-t, --threshold <t>` | Limiar de densidade da função de transferência, em [0,1] | `0.3` |
| `-s, --slope <s>` | Inclinação da função de transferência (≥ 0) | `0.05` |
| `-h, --help` | Mostra mensagem de ajuda | N/A |

Exemplo de uso: utilizando o arquivo de entrada `head-8bit.raw`, criar uma imagem de saída `saida.pgm` disparando raios ao longo do eixo z, calculando integrais de Simpson com 64 subintervalos, e usando uma inclinação da função de transferência igual a 5.0:

```
vri -a z -n 64 -s 5.0 head-8bit.raw saida.pgm
```

### Observações

As dimensões do volume de entrada (256 x 256 x 99) estão fixas em main.c. Por enquanto, o programa só aceita volumes com esse formato.