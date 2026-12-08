// Relatorio -- INF1608 Projeto: Visualizacao Volumetrica
// Formatacao reproduzida de docs/_template_projeto.docx.
// Regras do template: 4 a 6 paginas, entregar em PDF junto com o codigo fonte.
//
// Compilar:  typst compile docs/relatorio.typ
// Ao vivo:   typst watch docs/relatorio.typ

// ---------------------------------------------------------------------------
// Formatacao (nao precisa mexer)
// ---------------------------------------------------------------------------

#let cinza = rgb("#595959")

// Marcador para trechos ainda nao escritos (aparece em vermelho no PDF).
#let todo(body) = text(fill: red)[[TODO: #body]]

#set document(title: "Visualização Volumétrica")
#set text(font: ("Times New Roman", "TeX Gyre Termes", "Liberation Serif"),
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

// Corpo: justificado, 6pt apos cada paragrafo.
#set par(justify: true, leading: 0.65em, spacing: 0.65em + 6pt)

// Secoes: 14pt negrito, sem numeracao.
#set heading(numbering: none)
#show heading: set text(size: 14pt, weight: "bold")
#show heading: set block(above: 1.4em, below: 0.9em)

// Figuras: tabelas e codigos tambem contam como "Figura", como pede o template.
#set figure(kind: image, supplement: [Figura])
#set figure.caption(separator: [: ])
#show figure.caption: set text(size: 9pt, fill: cinza)
#show figure: set block(below: 1.2em)

// Codigo: Courier New 8pt com recuo de 1 cm (estilo "Codigo" do template).
#show raw: set text(font: ("Courier New", "Liberation Mono", "DejaVu Sans Mono"))
#show raw.where(block: true): set text(size: 8pt)
#show raw.where(block: true): it => pad(left: 1cm, it)
#show raw.where(block: false): set text(size: 11pt)

// Referencias: lista numerada "1."
#set enum(indent: 0.25in, body-indent: 0.25in)

// ---------------------------------------------------------------------------
// Titulo e autores
// ---------------------------------------------------------------------------

#align(center)[
  #v(6pt)
  #text(size: 16pt, weight: "bold")[Visualização Volumétrica]
  #v(4pt)
  #set par(spacing: 0.65em + 2pt)
  Nome do(a) Aluno(a) – matrícula

  Nome do(a) Aluno(a) – matrícula

  Nome do(a) Aluno(a) – matrícula
]
#v(1em)

// ---------------------------------------------------------------------------
= Introdução
// Apresentar o tema e o objetivo do projeto.
// Ideias: visualizacao volumetrica de um CT scan (256 x 256 x 99) por tracado de
// raio, usando o modelo de absorcao e emissao; objetivo de gerar a imagem PGM.

#todo[Apresentar o tema e o objetivo do projeto.]

// ---------------------------------------------------------------------------
= Desenvolvimento
// Descrever como o projeto foi desenvolvido, detalhar o problema e os metodos
// numericos usados. Livros, artigos e sites consultados devem ser referenciados [1].
// Figuras precisam de legenda e de referencia no texto (ex.: @fig:exemplo).
// Ideias: integral de renderizacao, interpolacao tri-linear, regra de Simpson com
// passo constante, funcao de transferencia, organizacao em modulos
// (volume, integrate, image, render).

#todo[Descrever o problema e os métodos numéricos empregados.]

A intensidade de cada pixel é dada pela Integral de Renderização Volumétrica:

$ I = integral_0^L tau(d(s)) e^(-integral_0^s tau(d(t)) dif t) dif s $

#figure(
  rect(width: 60%, height: 4cm, stroke: 0.5pt + cinza)[
    #align(center + horizon)[#text(fill: cinza)[imagem aqui]]
  ],
  // Trocar o rect por: image("caminho/para/imagem.png", width: 60%)
  caption: [Legenda da figura.],
) <fig:exemplo>

// Evitar codigo longo; preferir pseudo-codigo conciso. Trecho curto, inline:
```c
/* Exemplo de código inline */
double valor (double x);
```

// Trecho grande: apresentar e referenciar como figura (ex.: @fig:codigo).
// #figure(
//   ```c
//   ...
//   ```,
//   caption: [Descrição do trecho de código.],
// ) <fig:codigo>

// ---------------------------------------------------------------------------
= Resultados e Análise
// Secao mais importante. Apresentar e analisar resultados de experimentos de fato
// realizados, guiando-se pelas perguntas do enunciado. Cada resultado deve vir
// seguido de uma analise. Tabelas tambem sao apresentadas como figuras.
// Perguntas do enunciado:
//   - O programa gera corretamente a imagem final?
//   - Desempenho com diferentes passos de integracao? A qualidade e afetada?
//   - Funciona para diferentes modelos e funcoes de transferencia?
//   - O que mudaria para um raio de visualizacao com direcao qualquer?

#todo[Apresentar e analisar os resultados.]

// Exemplo de tabela como figura:
// #figure(
//   table(
//     columns: 3,
//     [*Passos*], [*Tempo (s)*], [*Erro*],
//     [8], [...], [...],
//     [64], [...], [...],
//   ),
//   caption: [Tempo de execução por número de passos.],
// ) <fig:tempos>

// ---------------------------------------------------------------------------
= Conclusão
// Listar, de forma sucinta, o trabalho realizado e os principais resultados.

#todo[Resumir o trabalho realizado e os principais resultados.]

// ---------------------------------------------------------------------------
= Referência

+ Nome dos Autores, _Título do Livro_, edição, Editora, ano.
+ Nome dos Autores, "Título do Artigo", Nome do Veículo onde foi Publicado, _páginas_, ano.
+ Nome dos Autores, "Título do Artigo", url do site, data da consulta.
