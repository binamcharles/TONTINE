#include<cstdio>
#include"../modele/Operation.h"
int main()
{
  std::printf("===TEST TONTINE ===\n");
  std::printf("---COTISATION---\n");
cotisation c(1, 15000);
std::printf("Type : %s\n", c.type());
std::printf("Montant : %ld\n", c.montant());
std::printf("Effet sur la caisse : %ld\n\n", c.effet_sur_la_caisse());
 std::printf("---PRET---\n");
  pret p(2, 20000, 10, 30);
  std::printf("Type : %s\n", p.type());
  std::printf("Montant : %ld\n", p.montant());
  std::printf("Effet : %ld\n\n", p.effet_sur_la_caisse());
  std::printf("---PENALITE---");
  penalite pen(3, 5000);
  std::printf("Type : %s\n", pen.type());
  std::printf("Montant : %ld\n", pen.montant());
  std::printf("Effet : %ld\n", pen.effet_sur_la_caisse());
return 0;
}
