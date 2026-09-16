# 08-conjuntos

## Algoritmo de ´merge´: intercalação de listas ligadas
### Algoritmo
  1. **Dois cursores**, um em cada lista, começando na cabeça de cada uma.
  2. **Um laço principal** que roda enquanto os dois cursores ainda apontam para elementos válidos. Dentro dele, sempre as mesmas três comparações possíveis entre as cabeças:
    - cabeça de `a` menor que a cabeça de `b`
    - cabeça de `a` maior que a cabeça de `b`
    - cabeça de `a` igual à cabeça de `b`
  3. **Um tratamento pro que sobra** quando um dos cursores chega ao fim antes do outro - porque nesse ponto não tem mais par para comparar, e você precisa decidir o que fazer com o restante da lista que não acabou.

Decidimos duas coisas: (a) se cria ou não um nó no resultado, e (b) quais cursores avançar

No caso dos três casos de comparação, o ***esqueleto*** é sempre o mesmo, o que muda é apenas a ***política*** (as perguntas "esse elemento entra no resultado?" e "o que faço com o resto?")

#### Por que o esqueleto pode ser o mesmo?
Como as duas listas estão ordenadas, o menor elemento ainda não processado sempre está na cabeça de uma das duas. Isso é verdade **independente** de qual operação de conjuntos você está calculando - é uma propriedade só das listas estarem ordenadas, não da operação. Por isso o jeito de "navegar" pelas duas listas (comparar cabeças, avançcar cursores) não muda; so muda o que você faz com a informação da comparação

### Algoritmo aplicado às operações entre conjuntos
  - **UNIÃO** -> a pergunta é "esse elemento está em pelo menos um dos dois?": sempre incluimos algo. No caso da igualdade, incluimos apenas uma vez (para não duplicar). Quando sobra resto de um dos lados, o resto inteiro entra, porque só estar um dos lados já basta
  - **INTERSECÇÃO** -> a pergunta é "esse elemento está nos dois ao mesmo tempo?": só é possível responder "sim" no caso de igualdade - se as cabeças são diferentes, o elemento menor não tem como ter um "par" na outra lista. O resto nunca entra, já que não tem mais ninguém do outro lado para formar par
  - **DIFERENÇA** a pergunta é "está em `a`, mas não está em `b`?". Isso quebra a simetria que a união e a interseção têm entre os dois lados:
    - Se a cabeça de `a` é menor, esse elemento de `a` não tem como estar em `b` -> **inclui**
    - Se a cabeça de `b` é menor, esse elemento de `b` é irrelevante pro resultado -> **_não_ inclui**
    - Se são iguais, o elemento foi "cancelado" por existir em `b` -> **não inclui**
    - No resto: só importa o que sobrou em `a` (inclui tudo), o que sobrou de `b` é descartado

## Algoritmo de inserção e remoção ordenada
### Inserção ordenada
**Ideia central**: para inserir um valor `x` numa lista já ordenada, você precisa achar o ponto exato onde tudo à esquerda é menor que `x` e tudo à direita é maior que `x` (ou igual). Uma vez achada essa "fronteira", basta inserir `x` nessa fronteira.

### Remoção ordenada
**Ideia central**: para inserir um valor `x` numa lista já ordenada, você precisa achar o ponto exato onde tudo à esquerda é menor que `x` e tudo à direita é maior que `x` (ou igual). Uma vez achada essa "fronteira", basta remover `x` nessa fronteira.
