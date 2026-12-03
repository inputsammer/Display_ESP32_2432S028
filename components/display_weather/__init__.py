import esphome.codegen as cg
import esphome.config_validation as cv
from esphome.components import esp32
from esphome.const import CONF_ID

DEPENDENCIES = ["esp32", "wifi"]
AUTO_LOAD = ["json"]

ns = cg.esphome_ns.namespace("display_weather")
DisplayWeather = ns.class_("DisplayWeather", cg.Component)
CONFIG_SCHEMA = cv.Schema(
    {cv.GenerateID(): cv.declare_id(DisplayWeather)}
).extend(cv.COMPONENT_SCHEMA)


async def to_code(config):
    esp32.include_builtin_idf_component("esp_http_client")
    esp32.add_idf_sdkconfig_option("CONFIG_MBEDTLS_CERTIFICATE_BUNDLE", True)
    var = cg.new_Pvariable(config[CONF_ID])
    await cg.register_component(var, config)
