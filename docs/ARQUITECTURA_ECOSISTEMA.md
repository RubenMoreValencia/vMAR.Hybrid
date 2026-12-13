# Lugar de Hybrid en el ecosistema

```mermaid
flowchart TD
  EQ["EQUDIF: modelo y campo"] --> H["Hybrid: modos, guardas y reinicios"]
  D["DinDifMBody: dinámica por contrato"] --> H
  H --> V["vMAR: integración de cada segmento"]
  C["Contact: leyes de contacto (futuro)" ] -. "composición futura" .-> H
```

El diagrama expresa responsabilidades y posibles contratos. H01 no enlaza EQUDIF, DinDifMBody ni Contact: recibe campos y eventos mediante callbacks. `vmar::core` es la dependencia compilada porque Hybrid delega los pasos a `vmar_step`. No se duplica el integrador y no se infieren capacidades DAE/contacto.
