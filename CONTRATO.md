# Contrato entre modulos

| Modulo | Dono | Depende de |
|---|---|---|
| volume.h / volume.c | A | nada |
| integrate.h / integrate.c | B | nada |
| image.h / image.c | C | nada |
| render.h / render.c, main.c | C | A, B, image |

## Convencoes
- Todos os reais sao `double`.
- Coordenadas parametricas e densidades em [0,1]; indice de voxel = k*ny*nx + j*nx + i.
- Retorno: ponteiro NULL ou -1 em erro; nada de `exit()` dentro de modulos.
- Quem aloca libera (`*_free` aceita NULL).
- Nao mudar assinatura de .h sem avisar o grupo (PR separado so para o .h).
- Cada modulo traz `test_<modulo>.c` com resposta conhecida:
  - Simpson: int_0^1 x^2 = 1/3; int_0^pi sen = 2.
  - ray_integral com tau constante c: I = 1 - exp(-c*L).
  - volume_sample: volume 2x2x2 sintetico (cantos, centro, bordas).
  - pgm_write: gerar o exemplo 24x7 do enunciado.

## Ordem sugerida
1. Hora 1: cada um commita stub compilavel (retorna valores fixos).
2. C monta main.c ponta a ponta com os stubs.
3. A e B substituem stubs; C roda experimentos (passos, tempos, outros modelos/tau).
