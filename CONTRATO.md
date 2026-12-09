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
- Cada modulo traz `test_<modulo>.c` com resposta conhecida.
