// Relatório -- INF1608 Projeto: Visualização Volumétrica
// Formatação baseada no template fornecido para a disciplina.
// Compilar: typst compile docs/relatorio.typ docs/relatorio.pdf

// ---------------------------------------------------------------------------
// Formatação
// ---------------------------------------------------------------------------

#let cinza = rgb("#595959")

#set document(title: "Visualização Volumétrica")
#set text(font: "Libertinus Serif",
          size: 12pt, lang: "pt", region: "br")

#set page(
  paper: "a4",
  margin: (top: 2.54cm, bottom: 2.54cm, x: 3.175cm),
  header: {
    set text(size: 9pt, fill: cinza)
    set par(justify: false, spacing: 0.4em)
    block(width: 100%, stroke: (bottom: 1pt + cinza), inset: (bottom: 3pt))[
      INF1608 – Análise Numérica \
      Departamento de Informática, PUC-Rio
    ]
  },
)

#set par(justify: true, leading: 0.65em, spacing: 0.65em + 6pt)
#set heading(numbering: none)
#show heading: set text(size: 14pt, weight: "bold")
#show heading: set block(above: 1.4em, below: 0.9em)

#set figure(kind: image, supplement: [Figura])
#set figure.caption(separator: [: ])
#show figure.caption: set text(size: 9pt, fill: cinza)
#show figure: set block(below: 1.2em)
#show raw: set text(font: "DejaVu Sans Mono")
#show raw.where(block: true): set text(size: 8pt)
#show raw.where(block: true): it => pad(left: 1cm, it)
#show raw.where(block: false): set text(size: 11pt)
#show table: set text(size: 10pt)
#set enum(indent: 0.25in, body-indent: 0.25in)

// ---------------------------------------------------------------------------
// Título e autores
// ---------------------------------------------------------------------------

#align(center)[
  #v(6pt)
  #text(size: 18pt, weight: "bold")[Visualização Volumétrica]
  #v(4pt)
  #set par(spacing: 0.65em + 2pt)
  João Marcelo Onofre – 2310397

  Pedro Barella – 2311203

  Pedro Cunha – 2310837
]
#v(1em)

// ---------------------------------------------------------------------------
= Introdução

A visualização volumétrica transforma um conjunto de dados tridimensional em
uma imagem bidimensional. Neste projeto, o volume representa um exame de
tomografia computadorizada (CT scan), armazenado como um arquivo bruto de
voxels de 8 bits com dimensões fixas de 256 × 256 × 99. Cada voxel é
interpretado como uma densidade normalizada no intervalo $[0, 1]$. O objetivo é
produzir uma imagem em tons de cinza no formato PGM a partir da integração da
contribuição de cada ponto atravessado por um raio de visualização.

O método implementado é um ray casting paralelo a um dos eixos coordenados
($X$, $Y$ ou $Z$). Para cada pixel da imagem, o programa percorre um raio de
comprimento unitário no volume, converte a densidade local em opacidade por
meio de uma função de transferência e calcula a intensidade resultante pela
Integral de Renderização Volumétrica. Esse modelo descreve a acumulação de
emissão atenuada pela opacidade encontrada anteriormente no raio. Isto é, voxels
muito opacos logo no início do raio ofuscam os que vêm depois (estruturas da 
frente "tapam" as de trás). 

Além de implementar a visualização, o trabalho teve como objetivos exercitar a
integração numérica e a interpolação de dados em uma aplicação completa. A
Regra de Simpson composta é usada para aproximar tanto a integral externa de
emissão quanto a integral interna de profundidade óptica. A organização em
módulos independentes permite testar o carregamento e a interpolação do volume,
a integração, a criação da imagem e o ray casting separadamente. Por fim, a
interface de linha de comando permite variar o eixo, o número de subintervalos,
os parâmetros da função de transferência e as dimensões da imagem.

// ---------------------------------------------------------------------------
= Desenvolvimento

== Formulação do problema

Seja $d(s)$ a densidade amostrada no ponto de posição $s$ ao longo de um raio
de comprimento $L$. A opacidade local é obtida por uma função de transferência
τ, e a intensidade acumulada no pixel é calculada por

$ I = integral_0^L τ(d(s)) e^(-integral_0^s τ(d(t)) dif t) dif s. $

O fator exponencial representa a atenuação: quanto maior a opacidade acumulada
antes de $s$, menor a contribuição desse ponto para a imagem. No programa, o
comprimento do raio é $L = 1$, pois as coordenadas do volume são normalizadas.
Não há um modelo de iluminação ou de cor; a intensidade escalar é convertida
diretamente para um nível de cinza.

O arquivo de entrada é lido por "volume_load" como uma sequência de bytes. O
índice linear utilizado é `index(i, j, k) = k * n_y * n_x + j * n_x + i`,
com $i$, $j$ e $k$ correspondendo, respectivamente, às coordenadas $x$, $y$ e
$z$. Para uma posição normalizada $(s,t,p)$, "volume_sample" limita cada
coordenada ao domínio $[0,1]$, encontra os oito voxels vizinhos e aplica
interpolação linear sucessivamente nas três direções. O resultado é dividido
por 255, preservando a interpretação da densidade em $[0,1]$. Essa escolha
torna a amostragem contínua por partes e evita que o raio fique restrito aos
centros dos voxels.

== Integração numérica e função de transferência

A Regra de Simpson composta aproxima uma integral em $[a,b]$ dividindo o
intervalo em $n$ subintervalos de passo constante $h = (b-a)/n$:

$ integral_a^b f(x) dif x approx h/3 (f(a) + f(b) + sum_(i=1)^(n-1) c_i f(a+i h)). $

Os coeficientes $c_i$ alternam entre 4 e 2, começando por 4, conforme a
paridade do índice.

O código exige pelo menos dois subintervalos e, quando recebe um valor ímpar,
ajusta-o para o próximo valor par. A função "ray_integral" usa a regra de
Simpson externa para a emissão. Em cada avaliação da função externa, uma nova
integração de Simpson calcula a profundidade óptica até a posição corrente.
Portanto, para um raio, o custo de avaliação cresce aproximadamente como
$O(n^2)$. Essa característica é importante na análise de desempenho, pois uma
imagem de 256 × 256 contém 65.536 raios.

A função de transferência disponível na interface de linha de comando é
linear por partes:

$ τ(d) = cases(0 & "se" d < "threshold", "slope" dot (d - "threshold") & "se" d >= "threshold"). $

O limiar elimina densidades abaixo de "threshold"; acima dele, a opacidade
cresce com inclinação "slope". Os valores padrão são 0,3 e 0,05. Como essa
função é passada ao integrador por meio do tipo "TransferFn", a arquitetura
permite substituir o modelo sem alterar a regra de Simpson ou o ray casting.
Neste trabalho, a implementação de usuário exposta pela CLI é a função linear;
os experimentos também verificam o comportamento para diferentes limiares e
inclinações.

== Ray casting e organização do software

O módulo "render" associa as coordenadas normalizadas $(u,v)$ do pixel à
direção do raio. O mapeamento usado é:

#figure(
  table(
    columns: 2,
    [*Eixo*], [*Coordenadas no volume*],
    [$X$], [$(s,t,p) = (r,u,v)$],
    [$Y$], [$(s,t,p) = (u,r,v)$],
    [$Z$], [$(s,t,p) = (u,v,r)$],
  ),
  caption: [Mapeamento do pixel e da posição $r$ ao longo do raio.],
) <fig:mapeamento>

Para uma dimensão maior que um, as coordenadas normalizadas são obtidas
dividindo a posição do pixel pela dimensão correspondente menos um; quando a
dimensão vale um, a coordenada é fixada em 0,5. A função de callback
"ray_density" aplica o mapeamento acima e chama "volume_sample". Em seguida,
"render_volume" chama "ray_integral", converte o resultado para um byte e
armazena o pixel na posição linear `py * width + px`.

O projeto foi dividido em quatro responsabilidades. O módulo "volume" carrega
os dados e interpola a densidade; "integrate" implementa Simpson, a função de
transferência e a integral de renderização; "image" aloca o framebuffer,
converte intensidades e escreve PGM ASCII (P2); e "render", junto de "main",
conecta os módulos e trata a linha de comando. Os erros de entrada, alocação,
leitura, renderização e escrita são reportados sem encerrar o processo dentro
dos módulos de biblioteca.

O fluxo principal pode ser resumido pelo seguinte pseudocódigo:

```text
volume <- carregar arquivo bruto (256, 256, 99)
para cada pixel (px, py):
    (u, v) <- normalizar coordenadas do pixel
    densidade(r) <- amostrar volume segundo o eixo escolhido
    intensidade <- integral_de_renderizacao(densidade, tau, 0, 1, n)
    imagem[px, py] <- arredondar(255 * clamp(intensidade, 0, 1))
escrever imagem no formato PGM P2
liberar memória da imagem e do volume
```

// ---------------------------------------------------------------------------
= Resultados e Análise

== Validação da implementação

O programa criou uma imagem de saída PGM ASCII com dimensões 256 × 256, usando 
alguns parâmetros diferentes dos _defaults_: 16 subintervalos de Simpson e slope 
de $tau$ igual a 5.0. Ela contém 65.536 pixels; o menor nível observado foi 0, 
o maior foi 189, a média foi 52,392 e 46.010 pixels foram diferentes de zero. 
A @fig:xaxis mostra a mesma saída convertida apenas para PNG para facilitar a
leitura no relatório. A estrutura do crânio aparece preservada, com regiões 
internas mais claras e áreas externas próximas de preto. Isso confirma, de forma 
visual, o fluxo completo entre leitura do volume, amostragem, integração, conversão
para byte e escrita do arquivo.

#figure(
  image("xaxis.png", width: 40%),
  caption: [Imagem PGM renderizada com raios paralelos ao eixo $X$.],
) <fig:xaxis>

Os testes automatizados também verificam propriedades locais importantes. O
teste do volume executou 46 verificações, incluindo leitura de arquivo,
indexação, casos de borda e exatidão da interpolação em campos lineares e em
um volume com um único voxel ativo. Os testes de integração verificam Simpson
em funções conhecidas, a função de transferência e o caso de densidade e
opacidade constantes. O teste de renderização verifica os três mapeamentos de
eixo, os limites do raio e as dimensões da imagem. Esses três conjuntos
passaram no ambiente utilizado. O teste de imagem foi compilado, mas não pôde
completar nesse ambiente Windows porque o caso que valida "pgm_write" cria o
arquivo temporário fixando o caminho Unix "/tmp"; a falha ocorre antes da
asserção do formato PGM e é uma limitação de portabilidade do teste, não uma
falha observada na escrita das imagens geradas pelo programa.

== Efeito do número de subintervalos

A Tabela @fig:desempenho apresenta medições para o eixo $X$, uma imagem de
256 × 256 pixels, "threshold = 0.3" e "slope = 5.0". Os tempos foram obtidos
em uma execução no ambiente Windows com MinGW e devem ser interpretados como
referência, não como uma medida independente de hardware. O aumento de $n$
eleva o custo de maneira acentuada: passar de 2 para 8 subintervalos aumentou
o tempo em aproximadamente 5,5 vezes, e passar de 8 para 16 aumentou-o em
aproximadamente 3,3 vezes. O comportamento é compatível com a dupla aplicação
da Regra de Simpson descrita na seção anterior.

#figure(
  table(
    columns: 5,
    [*Subintervalos*], [*Tempo (s)*], [*Mínimo*], [*Máximo*], [*Média*],
    [2], [0,499], [0], [255], [33,825],
    [8], [2,761], [0], [189], [30,097],
    [16], [9,107], [0], [160], [27,062],
  ),
  caption: [Tempo e estatísticas dos níveis de cinza para diferentes $n$.],
) <fig:desempenho>

O número de subintervalos também altera a imagem, pois modifica a
aproximação da profundidade óptica e da integral externa. A diferença média
absoluta entre as imagens com $n=2$ e $n=8$ foi de 29,239 níveis de cinza,
enquanto entre $n=8$ e $n=16$ foi de 11,340. Assim, o refinamento sucessivo
produz uma variação menor entre as duas últimas imagens, embora não seja
possível afirmar um erro absoluto sem uma solução analítica para o volume real.
Para uma execução interativa, valores pequenos de $n$ são úteis para testar a
pipeline; para a imagem final, valores maiores oferecem uma aproximação mais
estável ao custo de tempo quadrático por raio.

== Eixos e parâmetros da função de transferência

Com "n = 8", "threshold = 0.3" e "slope = 5.0", a média dos pixels foi 30,097
no eixo $X$, 29,195 no eixo $Y$ e 26,853 no eixo $Z$. O número de pixels não
nulos foi, respectivamente, 42.340, 32.851 e 26.112. A diferença não indica
erro por si só: cada eixo observa uma seção diferente do crânio e, portanto,
integra densidades distintas ao longo dos raios. Os testes de renderização,
por sua vez, garantem que a coordenada que varia ao longo do raio é justamente
a coordenada correspondente ao eixo selecionado.

Os parâmetros da função de transferência controlam diretamente o contraste.
Com "n = 8" e eixo $X$, os casos medidos foram:

#figure(
  table(
    columns: 4,
    [*Configuração*], [*threshold*], [*slope*], [*Média / máximo*],
    [Padrão], [0,3], [0,05], [0,297 / 2],
    [Mais contraste], [0,3], [5,0], [30,097 / 189],
    [Limiar maior], [0,5], [5,0], [9,076 / 136],
    [Limiar menor], [0,1], [5,0], [78,562 / 250],
  ),
  caption: [Efeito dos parâmetros da função de transferência linear.],
) <fig:transferencia>

O valor padrão gera uma imagem muito escura porque a inclinação 0,05 produz
opacidades pequenas. Aumentar a inclinação torna as estruturas visíveis;
aumentar o limiar elimina mais voxels e reduz a intensidade média, enquanto
diminuí-lo inclui uma parcela maior do volume e aumenta o contraste. A
interface de callback facilita a inclusão de funções não lineares no futuro,
mas essa extensão não foi implementada nem medida neste projeto.

Devido à escuridão percebida quando é utilizada a função de transferência com os
parâmetros padrão, uma nova alteração foi realizada no código para a versão mais 
recente do programa. O número no início do arquivo passou a depender do valor máximo
encontrado entre os pixels, não sendo mais 255 para qualquer imagem. Assim, as 
imagens com pixels fracos não ficam completamente escuras, mas ficam com um espectro
de cores mais limitado (o pixel mais forte determina o branco máximo). A @fig:newver é
um exemplo de um arquivo gerado com a função $tau$ padrão nessa nova versão: o contorno
do crânio agora aparece, mas a escala de cinza apresenta menor variação do mais claro
para o mais escuro. A @fig:newver é um caso extremo em que o maior valor que um pixel
conseguiu atingir foi 2 (devido ao slope fraco de $tau$), portanto, só estavam
disponíveis 3 tonalidades no espectro: 0x00, 0x01, e 0x02.

#figure(
  image("newver.png", width: 40%),
  caption: [Imagem gerada pela nova versão do programa. Os pixels mais brancos têm intensidade 2.],
) <fig:newver>

== Direção de visualização arbitrária

O código atual trabalha com três direções discretas porque "Axis" é um enum e
o mapeamento do raio usa uma das coordenadas normalizadas como parâmetro. Para
uma direção arbitrária seria necessário substituir esse enum por um vetor de
direção unitário e calcular a interseção do raio com a caixa do volume. Cada
raio começaria no ponto de entrada da caixa, terminaria no ponto de saída e
seria parametrizado por $x(r) = x_0 + r dot v$. A amostragem tri-linear já
aceita coordenadas normalizadas; portanto, a principal mudança ficaria no
"RayCastCtx" e no cálculo do intervalo válido de $r$. Também seria possível
usar um plano de imagem definido por dois vetores ortogonais à direção. Essa
generalização preservaria a integração e a função de transferência, mas
exigiria tratar raios que não intersectam o volume e definir a resolução e a
orientação da câmera.

// ---------------------------------------------------------------------------
= Conclusão

Foi implementado um pipeline completo de visualização volumétrica em C, sem
bibliotecas externas de renderização ou integração. O programa carrega um CT
scan de 8 bits, interpola densidades por interpolação tri-linear, integra a
contribuição de cada raio com a Regra de Simpson composta, aplica uma função
de transferência linear e grava a imagem final em PGM ASCII. A separação entre
volume, integração, imagem e renderização permitiu validar componentes e
facilitou a passagem de callbacks entre os módulos.

Os experimentos confirmaram que a saída fornecida possui o formato e as
dimensões esperados e produz uma visualização reconhecível do crânio. Também
mostraram o compromisso entre custo e qualidade numérica: o refinamento de
"n = 2" para "n = 16" reduz a variação entre aproximações sucessivas, mas faz o
tempo crescer de 0,499 s para 9,107 s em uma imagem 256 × 256. A função de
transferência altera fortemente o contraste e os três eixos produzem projeções
distintas, como esperado. Como continuidade, a principal extensão seria
suportar uma direção de câmera arbitrária e outros modelos de transferência.
