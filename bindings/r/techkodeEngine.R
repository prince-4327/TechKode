create_engine <- function(app_name = "TechKodeApp") {
  list(app_name = app_name)
}

boot_message <- function(engine) {
  paste("[R Binding] Booting", engine$app_name)
}
