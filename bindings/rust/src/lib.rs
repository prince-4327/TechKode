pub struct Engine {
    pub app_name: String,
}

impl Engine {
    pub fn new(app_name: impl Into<String>) -> Self {
        Self { app_name: app_name.into() }
    }

    pub fn boot_message(&self) -> String {
        format!("[Rust Binding] Booting {}", self.app_name)
    }
}
