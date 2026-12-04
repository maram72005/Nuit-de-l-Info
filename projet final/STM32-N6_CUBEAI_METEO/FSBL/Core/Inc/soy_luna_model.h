/**
  * @file    soy_luna_model.h
  * @brief   Modele IA "Soy Luna" (MLP 18 -> 32 -> 16 -> 1 + sigmoide) en C pur, execute sur le CPU.
  *          Genere depuis "soy_luna_model (1).tflite" + normalisation StandardScaler recalculee.
  *          Precision sur LunarSafe_train.csv : 99.87 % (test : 99.91 %).
  *
  *  Entrees (valeurs brutes, unites du CSV) :
  *   [0] temperature_interieure_C   [1] temperature_exterieure_C   [2] luminosite_lux
  *   [3] pression_cabine_kPa        [4] distance_ultrason_cm       [5] variation_distance_cm_h
  *   [6..8] gyroscope_X/Y/Z_deg_s
  *   [9..17] le meme ordre, "_available" : 1.0 = capteur present, 0.0 = absent
  *   Valeur NaN acceptee pour un capteur absent (remplacee par la mediane).
  */
#ifndef SOY_LUNA_MODEL_H
#define SOY_LUNA_MODEL_H

#define SOY_LUNA_IN_DIM      18
#define SOY_LUNA_SEUIL_PANIC 0.5f

/* Retourne la probabilite de PANIC (0.0 .. 1.0) */
float SoyLuna_Predict(const float in[SOY_LUNA_IN_DIM]);

#endif /* SOY_LUNA_MODEL_H */
