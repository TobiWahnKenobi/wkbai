---
title: Editor de generais da IA
order: 100
parent: ui/frontend/editors
translation-of: f876286db083
---

# Editor de generais da IA <!-- #ai-general-editor -->

Crie seus próprios generais da IA. Um general salvo aqui se junta aos do jogo na lista da sala de escaramuça (no nível dele) e pode ser sorteado como seu adversário na campanha. A IA Fazedor de reis lê os quatorze valores de personalidade dele para decidir como construir, lutar e tratar os outros jogadores.

![O Editor de generais da IA](shot:frontend-generaleditor)

## Retrato <!-- #portrait -->

A imagem do general na sala e nas mensagens dele durante o jogo. **<** e **>** percorrem os retratos; o contador entre eles mostra qual é o atual e quantos existem.

## Nome <!-- #name -->

O nome do general, com até 32 caracteres: clique na caixa e digite (ela começa vazia para um general novo). Ele é também o nome do arquivo; por isso, os caracteres que um nome de arquivo não aceita são ignorados. Salvar general da IA exige um nome. Ele aparece como você o digitou em qualquer [idioma](help:option/language); só os nomes dos generais do próprio jogo são traduzidos.

## Nível <!-- #tier -->

O botão abaixo das setas do retrato, **Nível: …**: o nível do general, **Recruta**, **Veterano** ou **Elite**. Um clique passa para o próximo. A sala de escaramuça lista o general neste nível, e a campanha sorteia os generais por nível.

## Caminho <!-- #path -->

O botão abaixo do nível, **Caminho: …**: o lado do general entre os três caminhos do jogo, **Paganismo**, **Renascença** ou **Império**. Um clique passa para o próximo.

## Tudo aleatório <!-- #randomise-all -->

Dá a cada controle um valor aleatório e sorteia um retrato. O nome, o nível, o caminho e a história não mudam.

## Comportamento militar <!-- #military-behaviour -->

Sete controles deslizantes de 0 a 100, cada um com o seu valor à vista. Um controle com duas pontas pende para uma ou para a outra; 50 é o meio.

- **Economia - Militar:** desenvolver a cidade ou reforçar o exército.
- **Saques - Cerco:** ataques pequenos e rápidos ou investidas completas contra cidades.
- **Paganismo - Renascença - Império:** qual dos três caminhos de pesquisa ele prefere.
- **Infantaria - Cavalaria:** soldados a pé ou a cavalo.
- **Pesada - Leve:** tropas com armadura pesada ou tropas leves e rápidas.
- **Liderança:** a qualidade com que comanda os exércitos.
- **Fervor:** o ímpeto com que se lança à luta.

## Comportamento diplomático <!-- #diplomatic-behaviour -->

Mais sete controles, para o modo como o general trata os outros jogadores quando a diplomacia é permitida.

- **Bajulador - Neutro - Arrogante:** humilde e prestativo, equilibrado ou soberbo.
- **Frequência diplomática:** com que frequência faz ofertas e muda suas relações.
- **Ganância:** quanto quer em troca, por exemplo em tributos.
- **Traição:** com que facilidade rompe uma aliança.
- **Orgulho:** quanto uma ofensa pesa para ele.
- **Cordialidade:** quanta simpatia tem pelos outros.
- **Loquacidade:** com que frequência manda mensagens.

## Seus generais <!-- #your-generals -->

O botão à esquerda de Excluir percorre os generais que você criou e carrega os valores de cada um para você mudá-los. Ele mostra o nome do general em edição ou, enquanto você edita um novo, **Seus generais (n)**, com a quantidade que já criou. Enquanto você não tiver salvado nenhum, ele diz **Seus generais: nenhum ainda** e fica cinza.

## Excluir <!-- #delete -->

Exclui o general em edição, depois de perguntar. Só os seus próprios generais podem ser excluídos.

## Novo general da IA <!-- #new-ai-general -->

Começa um general novo: todos os controles de volta a 50, o primeiro retrato, Veterano, Renascença, sem nome e sem história.

## História <!-- #background -->

A caixa comprida acima de Salvar general da IA: a história do general, com até 200 caracteres, opcional. A sala de escaramuça a mostra ao lado do retrato quando o general está escolhido ou sob o mouse.

## Salvar general da IA <!-- #save-ai-general -->

Salva o general (uma mensagem confirma). Se você salvar com o nome de um general que já criou, ele é substituído. O arquivo vai para a sua pasta de usuário (`%APPDATA%\wkbai\saved\Warrior Kings Game Set\AI Generals`), nunca para a pasta do jogo.

## Voltar <!-- #back -->

Volta à tela [Editores](editors/index.md). As alterações que você não salvou se perdem.

## Dicas <!-- #tips -->

- No multijogador, os generais criados pelo anfitrião são enviados a todos os convidados; assim, todos jogam com a mesma lista.
- Para testar um general, comece uma escaramuça, selecione uma posição da IA na [aba Jogadores](skirmish/players.md) e escolha-o no nível dele.

> wkbai: a janela do original tem ainda uma caixa “aleatório” em cada controle e uma lista de personalidades para as mensagens; o wkbai ainda não tem nenhuma das duas.
