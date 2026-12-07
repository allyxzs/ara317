# ARA 317 — A Agente Matemática em C

> **317 é primo.**
> Não se divide por nada além de 1 e de si mesmo. Não se decompõe, não se
> dilui, não aceita atalho. A ARA 317 é assim: um único propósito, feito
> com precisão de bisturi — matemática, em C puro.

A **ARA 317** é uma agente matemática escrita em **C (C99)**, sem nenhuma
dependência além da biblioteca padrão (`libc` + `libm`). Ela conversa em
português, entende expressões, resolve equações, deriva, integra, opera
matrizes, resolve sistemas lineares, faz estatística e brinca com teoria
dos números — tudo num binário de poucos kilobytes que roda em qualquer
lugar onde exista um compilador C.

Ela é a irmã caçula da [ARA 315](https://github.com/allyxzs/ara315)
(escrita em Go). Mesma personalidade, outro temperamento: onde a 315 é
uma agente de rede com API HTTP, a 317 é uma ferramenta de bancada —
rápida, leve e direta, como um bom programa em C deve ser.

---

## 🔢 Por que 317?

O número **317** não foi sorteado — foi escolhido:

| Propriedade | Valor |
|---|---|
| É primo? | ✅ Sim — 317 não tem divisores além de 1 e de si mesmo |
| É primo de Chen? | ✅ Sim — 317 + 2 = 319 = 11 × 29 |
| É primo de Eisenstein? | ✅ Sim |
| É o 66º número primo | 2, 3, 5, …, 317 |
| Soma dos dígitos | 3 + 1 + 7 = **11** (também primo) |
| Soma de dois quadrados | 317 = 14² + 11² |
| Em binário | `100111101` |

Um número que é primo, soma primo e palíndromo em binário não podia
chamar outra coisa senão uma agente que só faz uma coisa — e faz bem.

---

## ✨ O que ela sabe fazer

### 🧮 Expressões

Um avaliador completo, com precedência correta, parênteses, potências
associativas à direita e 14 funções:

```
ara317 "2*(3+4)^2"      → 98
ara317 "sin(pi/2)"      → 1
ara317 "sqrt(144)"      → 12
ara317 "log(1000)"      → 3
ara317 "2^3^2"          → 512
```

Funções: `sin cos tan asin acos atan sinh cosh tanh log ln sqrt abs exp`
Constantes: `pi`, `e`

### 🧩 Equações

Newton-Raphson com multiplicação implícita — escreva como no caderno:

```
ara317 "resolver 2x+3=7"    → x = 2
ara317 "resolver x^2-4=0"   → x = 2  (chute inicial 1; chute -1 encontra x = -2)
```

### 📈 Derivada e integral

Derivada por diferença central, integral pela regra de Simpson
(1000 subintervalos):

```
ara317 "derivada x^2 em 3"          → 6
ara317 "integral x^2 de 0 ate 3"    → 9
```

### 🔢 Matrizes

Soma, produto, transposta, determinante (eliminação de Gauss com
pivoteamento parcial), inversa (Gauss-Jordan) e sistemas lineares:

```
ara317 "matriz det [[1,2],[3,4]]"
ara317 "matriz inv [[1,2],[3,4]]"
ara317 "matriz transp [[1,2],[3,4]]"
ara317 "matriz soma [[1,2],[3,4]] + [[5,6],[7,8]]"
ara317 "matriz mult [[1,2],[3,4]] * [[5,6],[7,8]]"
ara317 "sistema [[2,1],[1,3]] = [5,10]"   → x1 = 1, x2 = 3
```

### 📉 Estatística

```
ara317 "media 2 4 4 4 5 5 7 9"      → 5
ara317 "mediana 2 4 4 4 5 5 7 9"    → 4.5
ara317 "moda 2 4 4 4 5 5 7 9"       → [4]
ara317 "desvio 2 4 4 4 5 5 7 9"     → 2
ara317 "variancia 2 4 4 4 5 5 7 9"  → 4
```

### 🔍 Teoria dos números

```
ara317 "primos 50"     → [2 3 5 7 11 13 17 19 23 29 31 37 41 43 47]
ara317 "primo 317"     → ✅ 317 é primo!
ara317 "fib 10"        → 55
ara317 "fatorial 5"    → 120
ara317 "mdc 48 18"     → 6
ara317 "mmc 4 6"       → 12
```

---

## 💬 Conversando com ela

Sem argumentos, a ARA 317 abre um **chat interativo** em português:

```bash
$ ./ara317

 █████╗ ██████╗  █████╗     ██████╗  ██╗███████╗
██╔══██╗██╔══██╗██╔══██╗    ╚════██╗███║╚════██║
███████║██████╔╝███████║     █████╔╝╚██║███████║
██╔══██║██╔══██╗██╔══██║    ╚═══██╗ ██║╚════██║
██║  ██║██║  ██║██║  ██║    ██████╔╝ ██║███████║
╚═╝  ╚═╝╚═╝  ╚═╝╚═╝  ╚═╝    ╚═════╝  ╚═╝╚══════╝
  Agente matemática em C — expressões, equações,
  derivadas, integrais, matrizes e estatística.

ara317 › 2*(3+4)^2
🧮 2*(3+4)^2 = 98

ara317 › resolver x^2-4=0
✅ x^2-4=0  →  x = 2

ara317 › ajuda
📖 O que a ARA 317 sabe fazer: ...

ara317 › sair
👋 Até mais! A ARA 317 fica por aqui — quando precisar de matemática, é só chamar.
```

Ela também aceita **uma expressão por vez** (modo rápido) e **lotes**
em arquivo — uma conta por linha, linhas com `#` são ignoradas:

```bash
./ara317 "integral x^2 de 0 ate 3"
./ara317 --arquivo contas.txt
```

---

## 🛠️ Como compilar e rodar

Pré-requisitos: apenas um compilador C (`gcc` ou `clang`) e `make`.

```bash
git clone https://github.com/allyxzs/ara317.git
cd ara317
make            # compila o binário ./ara317
make test       # compila e roda os 43 testes
make run        # compila e abre o chat
make clean      # remove os arquivos gerados
```

Não há `go.mod`, não há `npm install`, não há download de pacotes.
`make` e pronto. O binário final tem poucos kilobytes e roda em
Linux, macOS e Windows (MinGW).

---

## 🧱 Arquitetura — por dentro do C

O projeto foi organizado para ser lido como um livro de C, não como
um amontoado de funções:

```
ara317/
├── Makefile            # build, test, run, clean
├── README.md
├── src/
│   ├── ara317.h        # a API pública inteira, num só lugar
│   ├── main.c          # REPL, modo rápido e modo lote (--arquivo)
│   ├── expr.c          # parser recursivo descendente (a gramática)
│   ├── numeric.c       # derivada, Simpson, Newton, equações
│   ├── matrix.c        # matrizes, Gauss, Gauss-Jordan
│   ├── stats.c         # estatística, primos, Fibonacci
│   └── agent.c         # a conversa em português (os comandos)
└── tests/
    └── test_main.c     # 43 verificações, sem framework externo
```

### O parser — `expr.c`

Uma **descida recursiva** clássica, espelhando a gramática da matemática:

```
expr  := termo (('+' | '-') termo)*
termo := fator (('*' | '/' | '%') fator)*
fator := base ('^' fator)?          ← potência associativa à direita
base  := número | variável | função '(' expr ')' | '(' expr ')' | '-' base
```

É por isso que `2^3^2` dá 512 (e não 64), e que `2+3*4` dá 14 (e não 20).
O parser devolve mensagens de erro em português, com a posição do
problema — `"símbolo inesperado '%'"`, `"divisão por zero"`,
`"esperava ')'"`.

### O cálculo numérico — `numeric.c`

- **Derivada**: diferença central, `f'(x) ≈ (f(x+h) − f(x−h)) / 2h`.
- **Integral**: regra de Simpson com 1000 subintervalos.
- **Equações**: Newton-Raphson sobre `f(x) = esquerda − direita`.
  Antes de resolver, um pré-processador insere a multiplicação
  implícita (`2x` vira `2*x`), para que a equação aceite a notação
  do caderno.

### As matrizes — `matrix.c`

Tudo com alocação dinâmica (`malloc`/`free`) e **pivoteamento parcial**:
antes de cada eliminação, a linha com o maior valor absoluto na coluna
sobe para o pivô. Isso evita divisões por números quase zero e mantém
a precisão mesmo em matrizes mal condicionadas. A inversa é calculada
por Gauss-Jordan sobre a matriz aumentada `[A | I]`.

### A agente — `agent.c`

Uma função, `ara_agent_handle()`, recebe uma linha e devolve a resposta
— o que torna a ARA 317 fácil de embutir em qualquer programa C.
Os comandos são todos em português, e qualquer linha que não seja um
comando é tentada como expressão: a agente nunca responde "comando
desconhecido" sem antes tentar calcular.

---

## ✅ Testes

43 verificações em `tests/test_main.c`, sem framework — apenas
`assert` manual e um contador de falhas:

```bash
$ make test
43 verificações, 0 falhas
```

Os testes cobrem: precedência e associatividade do parser, erros
(divisão por zero, função desconhecida), derivada e integral contra
valores exatos, as duas raízes de `x^2-4=0`, multiplicação e inversa
de matrizes, sistema linear, média/mediana/moda/desvio, `mdc`,
`mmc`, fatorial, primalidade (incluindo o 317, claro), primos por
crivo de Eratóstenes e Fibonacci — e a própria conversa da agente,
comando a comando.

---

## 🆚 ARA 315 × ARA 317

| | ARA 315 | ARA 317 |
|---|---|---|
| Linguagem | Go | C |
| Dependências | zero | zero (só `libc` + `libm`) |
| Interface | chat + API HTTP (`:8080`) | chat + linha de comando + lote |
| Tamanho do binário | alguns MB | poucos KB |
| Espírito | agente de rede | ferramenta de bancada |
| Número | 315 = 3² × 5 × 7 | 317 = primo, soma de dois quadrados |

As duas entendem os mesmos comandos em português. Use a 315 quando
quiser uma API, e a 317 quando quiser velocidade e simplicidade.

---

## 🗺️ Roteiro

- [ ] Modo `--json` para respostas estruturadas
- [ ] Gráfico ASCII de funções (`grafico x^2 de -5 ate 5`)
- [ ] Frações exatas (`1/3` como `1/3`, não `0.333333333333`)
- [ ] Números complexos (`(1+2i)*(3-4i)`)
- [ ] Regressão linear (`regressao x y`)
- [ ] Resolver sistemas por eliminação com frações exatas

---

## 📜 Licença

MIT — use, estude, modifique e compartilhe à vontade.

---

<p align="center"><i>Feito com C, café e o número 317 — que não se divide por nada, exceto pela curiosidade.</i></p>
