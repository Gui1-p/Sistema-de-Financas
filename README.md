# Sistema de Finanças

Controle financeiro pessoal, feito para ser simples e melhor que o papel: lançar rápido, ver o mês e saber quanto vem na fatura. Roda na rede de casa, e os dados ficam nela.

> **Em reconstrução.** O projeto está saindo de um app desktop em Qt para um servidor em C++ com interface web. A nova versão ainda não é utilizável, e o código na raiz ainda é o do app antigo.

## Arquitetura planejada

Um único servidor em C++ atende a interface web, o Home Assistant e um display com ESP32.

```mermaid
flowchart LR
    web["Interface web (PWA)"] <-->|HTTP/JSON| server["Servidor C++"]
    server --> core["core: domínio"]
    server --> persistencia["persistencia: arquivo próprio"]
    server -->|MQTT, só agregados| broker["Broker MQTT"]
    broker --> ha["Home Assistant"]
    broker --> esp["Display ESP32"]
```

| Pasta | Conteúdo |
| --- | --- |
| `core/` | Domínio em C++20 puro |
| `persistencia/` | Repositório de dados e formato de arquivo próprio |
| `server/` | API HTTP/JSON e publicação MQTT |
| `web/` | Interface PWA em Vite + TypeScript |
| `firmware/esp32/` | Display que mostra saldo, fatura e sobra |
| `tests/` | Testes do C++ |
| `docs/` | Contratos, formato de arquivo e decisões (ADRs) |

As pastas surgem conforme as issues avançam.

## Andamento

A v1.0 fica pronta ao fim da M4.

- [M0: Fundação](https://github.com/Gui1-p/Sistema-de-Financas/milestone/1)
- [M1: Modelo correto](https://github.com/Gui1-p/Sistema-de-Financas/milestone/2)
- [M2: Cartão, parcelas e recorrências](https://github.com/Gui1-p/Sistema-de-Financas/milestone/3)
- [M3: Persistência](https://github.com/Gui1-p/Sistema-de-Financas/milestone/4)
- [M4: Servidor e interface](https://github.com/Gui1-p/Sistema-de-Financas/milestone/5)
- [M5: MQTT, Home Assistant e ESP32](https://github.com/Gui1-p/Sistema-de-Financas/milestone/6)

## App antigo (Qt)

A última versão do app desktop está na tag [`v0-qt`](https://github.com/Gui1-p/Sistema-de-Financas/tree/v0-qt):

```
git checkout v0-qt
```

Para compilar, abra `Sistema_Financas.pro` no Qt Creator com um kit do Qt 6. Ele foi desenvolvido com Qt 6.11.1 e MinGW 64-bit.

## Como o projeto é feito

O C++ com lógica é escrito por mim, como aprendizado. A interface web e a infraestrutura são feitas pelo [Claude Code](https://claude.com/claude-code), com a minha revisão. As regras do projeto estão no [CLAUDE.md](CLAUDE.md).
