package com.example.andriodapp

data class ScreeningResult(
    val firstExamAge: Double,
    val overdiagnosisProbability: Double,
    val medianLeadTime: Double,
    val modeLeadTime: Double,
    val lifetimeRisk: Double
) {
    constructor(arr: DoubleArray) : this(arr[0], arr[1], arr[2], arr[3], arr[4])
}