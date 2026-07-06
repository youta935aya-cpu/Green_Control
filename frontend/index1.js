// humidityAir
// :
// 62.8
// humiditySoil
// :
// 57
// lightPercent
// :
// 100
// pump
// :
// "🛑 Pompe ARRÊTÉE !"
// rainPercent
// :
// 0
// temperature
// :
// 25
// water
// :
// "OK"

const HandelGetAPiUsinGFeach = async (api) => {
  try {
    const rep = await fetch(api);
    const data = await rep.json();
    return data;
  } catch (error) {
    console.log("Erreur API:", error);
  }
};

// Récupération des éléments HTML
let temp = document.getElementById("tem");
let Humidity = document.getElementById("Humidity");
let Soil = document.getElementById("Soil");
let rain = document.getElementById("rain");
let Light = document.getElementById("Light");
let waterlevel = document.getElementById("waterlevel");
let waterbox = document.querySelector(".water-fill");
let parentdiv = document.querySelector(".parentdiv");

// Rafraîchissement automatique chaque seconde (1000 ms)
setInterval(async () => {
  const datforFrontned = await HandelGetAPiUsinGFeach(
    "http://127.0.0.1:8000/api",
  );

  if (!datforFrontned || datforFrontned.error) {
    console.log("Pas de données reçues");
    return;
  }

  // 1. Affichage des textes sur le site
  temp.innerText = `${datforFrontned.temperature} °C`;
  Humidity.innerText = `${datforFrontned.humidityAir} %`;
  Soil.innerText = `${datforFrontned.humiditySoil} %`; // Correction: % mouch °C
  rain.innerText = `${datforFrontned.rainPercent} %`;
  Light.innerText = `${datforFrontned.lightPercent} %`;
  waterlevel.innerText = `${datforFrontned.water.includes("OK") ? "Optimal" : "Empty"}`;

  // 2. Changement de couleur du réservoir d'eau (CSS Classes)
  if (datforFrontned.water.includes("OK")) {
    waterbox.classList.add("water-fill");
    waterbox.classList.remove("water-fillRed");
  } else {
    waterbox.classList.add("water-fillRed");
    waterbox.classList.remove("water-fill");
  }

  // 3. Animation HTML de la pompe (Si activée ou arrêtée)
  if (datforFrontned.pump.includes("ACTIVÉE")) {
    parentdiv.innerHTML = `
        <div class="pump-container">
          <div class="pump-body">
            <div class="pump-nozzle"></div>
            <div class="water"></div>
            <div class="water"></div>
            <div class="water"></div>
          </div>
        </div>`;
  } else {
    parentdiv.innerHTML = `
        <div class="pump-container">
          <div class="pump-body">
            <div class="pump-nozzle"></div>
          </div>
        </div>`;
  }
}, 1000);
