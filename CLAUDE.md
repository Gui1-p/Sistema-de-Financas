# Sistema de Finanças

Controle financeiro pessoal. Objetivo: simples e melhor que o papel.
O dono quer evoluir em C++; a interface web é inteiramente sua (Claude).

## Estado atual
- A arquitetura abaixo é o destino. O código na raiz ainda é o app antigo em Qt Widgets, preservado na tag `v0-qt`.
- As pastas novas e os comandos de C++ passam a existir na #1; os comandos da web, na #31.
- Atualize esta seção quando uma issue mudar esse estado.

## Arquitetura
- core/: domínio em C++20 puro. Sem dependências externas.
- persistencia/: interface Repositorio + formato próprio (docs/formato-arquivo.md).
- server/: HTTP/JSON (docs/api.md) + MQTT (docs/contrato-mqtt.md). Entrega a web compilada.
- web/: PWA em Vite + TypeScript. Só conversa com o server via docs/api.md.
- firmware/esp32/: assina MQTT, mostra agregados.

## Regras invioláveis
- Dinheiro = int64_t em centavos (tipo Dinheiro), inclusive em JSON e MQTT. Nunca float/double.
- Saldo é sempre derivado das transações; nunca armazenado.
- Transferências não contam em entradas/saídas do mês.
- Enums persistidos por valor explícito.
- Mudança de formato de arquivo incrementa VERSAO e tem migração.
- MQTT e ESP32 recebem só agregados, nunca transações.
- Mudar api.md ou contrato-mqtt.md exige issue própria.
- Nenhum `#include <Q...>` em core/.

O código herdado do app Qt ainda viola algumas destas regras (valores em `double`, por exemplo). Cada correção tem a sua issue; não corrija de passagem.

## Como trabalhar
- Uma issue por sessão. Não mexa fora do escopo; anote sugestões no PR.
- Proponha um plano antes de codar.
- Label `aprender` (todo C++ com lógica): NÃO implemente. Explique, revise, aponte bugs, sugira testes.
- Label `delegar` (web, infra): implemente com testes; capriche no visual da web, responsiva e com tema escuro.
- A label da issue decide, mesmo em C++ do core (#2, #6 e #9 são `delegar`). Sem nenhuma das duas, pergunte.
- Commits: Conventional Commits em português.

## Fluxo no GitHub
- Uma issue → uma branch → um PR. Nada vai direto para a `main`.
- Branch: `tipo/<número>-descricao-curta`, por exemplo `feat/12-ciclo-cartao`.
- PR: título no formato do commit, `Closes #N` no corpo. Merge com squash, feito pelo dono depois de ler o diff.
- Ideia nova vira issue com a label `ideia`, no milestone Backlog.
- Decisão de arquitetura que mudar entra como ADR em docs/adr/.

## Comandos
- C++: cmake -B build && cmake --build build && ctest --test-dir build --output-on-failure
- Web: cd web && npm ci && npm run build
