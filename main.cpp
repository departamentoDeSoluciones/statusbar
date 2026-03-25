// STATUS YEAR BAR
// Este progra cumple la funcion de mostrar de manera gráfica el progreso actual
// del año, mes y dia. Se muestran tres barras de progreso, cada una representa
// magnitud de tiempo diferente, el progreso de la barra es calculado con al
// momento de ejecucion y el fin del añp. se debe actaulizar cada 10 segundos,
// por ende, los incrementos en la barra deben ser visibles. El programa corre
// en terminal. el diseño de sistema e interfaz se encuentra en: el programa
// esta escrito en ingles.
//
#include <chrono>
#include <iostream>
#include <thread>
using namespace std::chrono;

class ElAhora {
public:
  float dia = 0.0f;
  float mes = 0.0f;
  float anio = 0.0f;

  void upDate() {
    auto now = system_clock::now();
    setDia(now);
    setMes(now);
    setAnio(now);
  }

private:
  void setDia(system_clock::time_point now) {
    auto local = now - hours{6};
    auto start = floor<days>(local);
    auto end = start + days{1};
    dia = duration<float>(local - start).count() /
          duration<float>(end - start).count() * 100.0f;
  }
  void setMes(system_clock::time_point now) {
    auto start = floor<months>(now);
    auto end = start + months{1};
    mes = duration<float>(now - start).count() /
          duration<float>(end - start).count() * 100.0f;
  }
  void setAnio(system_clock::time_point now) {
    auto start = floor<years>(now);
    auto end = start + years{1};
    anio = duration<float>(now - start).count() /
           duration<float>(end - start).count() * 100.0f;
  }
};

const int ancho = 60;
const int alto = 1;

struct Bar {
  void render(float porcentaje) {
    int limite = static_cast<int>((porcentaje / 100.0f) * ancho);

    for (int i = 0; i < alto; i++) {
      for (int j = 0; j < ancho; j++) {
        if (j < limite)
          std::cout << "█";
        else
          std::cout << "░";
      }
      std::cout << "\n";
    }
  }
};

int main() {
  ElAhora ahora;
  Bar barra;
  std::cout << "\033[32m"; // activar verde
  std::cout << "\033[2J\033[1;1H";
  while (true) {
    std::cout << "\033[2J\033[1;1H";
    ahora.upDate();
    barra.render(ahora.dia);
    std::cout << "Día: " << ahora.dia << "%\n\n";

    barra.render(ahora.mes);
    std::cout << "Mes: " << ahora.mes << "%\n\n";

    barra.render(ahora.anio);
    std::cout << "Año: " << ahora.anio << "%\n\n";
    std::cout.flush();
    std::this_thread::sleep_for(seconds(15));
  }
}
