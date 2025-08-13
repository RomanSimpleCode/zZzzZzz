
# project_exporter.py
# Содержит функции экспорта .ned, .ini и всей структуры проекта OMNeT++

import os
from tkinter import filedialog, messagebox

class ProjectExporter:
    def __init__(self, node_manager, network_name_var, node_settings, routing_protocol, node_centers, connections, traffic, chosen_path, log_callback, 
                 sim_time_var=None, sim_unit_var=None, node_radius=None, node_mobility=None, radio_medium_settings=None, visualizer_settings=None,
                 node_types=None):
        self.node_manager = node_manager
        self.network_name_var = network_name_var
        self.routing_protocol = routing_protocol
        self.node_centers = node_centers
        self.connections = connections
        self.traffic = traffic
        self.chosen_path = chosen_path
        self.log_action = log_callback

        self.sim_time_var = sim_time_var
        self.sim_unit_var = sim_unit_var
        self.node_radius = node_radius or {}
        self.node_mobility = node_mobility or {}
        self.radio_medium_settings = radio_medium_settings or {}
        self.visualizer_settings = visualizer_settings or {}
        self.node_types = node_types or {}
        self.node_settings = node_settings or {}
        self.node_mobility_params = self.node_manager.node_mobility_params

    def validate_network(self):
        if not self.node_centers:
            return False, "Сеть должна содержать хотя бы один узел"
        if len(self.node_centers) >= 2 and not self.connections:
            return False, "Сеть с двумя и более узлами должна содержать соединения"
        return True, ""

    def export_project_structure(self):	# Создание структуры проекта
        # Валидация
        valid, message = self.validate_network()
        if not valid:
            messagebox.showwarning("Ошибка валидации", message)
            return

        net_name = self.network_name_var.get().strip() or "MyNetwork"
        project_path = self.chosen_path
        sim_path = os.path.join(project_path, "simulations")
        os.makedirs(sim_path, exist_ok=True)
    
        # 0) Создаём Makefile
        makefile_path = os.path.join(project_path, "Makefile")
        with open(makefile_path, "w", encoding="utf-8") as f:
            f.write(
                "all:\n"
                "\t@echo \"Nothing to build\"\n"
                "\n"
                "clean:\n"
                "\t@echo \"Nothing to clean\"\n"
            )
        self.log_action("Makefile создан")
    
        # 1) Генерируем .project и .cproject
        self.write_project_file(project_path)
        self.write_cproject_file(project_path)
    
        # 2) package.ned
        package_path = os.path.join(sim_path, "package.ned")
        with open(package_path, "w", encoding="utf-8") as f:
            f.write(f"package {net_name};\n")
        self.export_ned(path=package_path)
    
        # 3) omnetpp.ini
        ini_path = os.path.join(sim_path, "omnetpp.ini")
        self.export_ini(path=ini_path)

        # 4) .nedfolders
        nedfolders_path = os.path.join(project_path, ".nedfolders")
        with open(nedfolders_path, "w", encoding="utf-8") as f:
            f.write("simulations\n")
        self.log_action(".nedfolders файл создан")

        # 5) .nedexclusions
        nedexclusions_path = os.path.join(project_path, ".nedexclusions")
        with open(nedexclusions_path, "w", encoding="utf-8") as f:
            f.write("")  # пустой, если нет исключений
        self.log_action(".nedexclusions файл создан")

        # 6) .oppbuildspec
        oppbuildspec_path = os.path.join(project_path, ".oppbuildspec")
        oppbuildspec_content = '''<?xml version="1.0" encoding="UTF-8" standalone="no"?>
        <buildspec version="4.0">
            <dir path="." type="custom"/>
        </buildspec>
        '''
        with open(oppbuildspec_path, "w", encoding="utf-8") as f:
            f.write(oppbuildspec_content)
        self.log_action(".oppbuildspec файл создан")

        # 8) .settings/
        self.write_settings_files(project_path)
        self.log_action("org.eclipse.core.resources.prefs создан")

        self.log_action(f"Структура OMNeT++ проекта готова: {project_path}")

    def write_project_file(self, project_path):	# Создание .project файла
        project_name = os.path.basename(project_path)

        content = f'''<?xml version="1.0" encoding="UTF-8"?>
    <projectDescription>
        <name>{project_name}</name>
        <comment></comment>
        <projects>
            <project>inet4.5</project>
        </projects>
        <buildSpec>
            <buildCommand>
                <name>org.omnetpp.cdt.MakefileBuilder</name>
                <arguments>
                </arguments>
            </buildCommand>
            <buildCommand>
                <name>org.omnetpp.scave.builder.vectorfileindexer</name>
                <arguments>
                </arguments>
            </buildCommand>
            <buildCommand>
                <name>org.eclipse.cdt.managedbuilder.core.genmakebuilder</name>
                <triggers>clean,full,incremental,</triggers>
                <arguments>
                </arguments>
            </buildCommand>
            <buildCommand>
                <name>org.eclipse.cdt.managedbuilder.core.ScannerConfigBuilder</name>
                <triggers>full,incremental,</triggers>
                <arguments>
                </arguments>
            </buildCommand>
        </buildSpec>
        <natures>
            <nature>org.eclipse.cdt.core.cnature</nature>
            <nature>org.eclipse.cdt.core.ccnature</nature>
            <nature>org.eclipse.cdt.managedbuilder.core.managedBuildNature</nature>
            <nature>org.eclipse.cdt.managedbuilder.core.ScannerConfigNature</nature>
            <nature>org.omnetpp.main.omnetppnature</nature>
        </natures>
    </projectDescription>
    '''
        path = os.path.join(project_path, ".project")
        with open(path, "w", encoding="utf-8") as f:
            f.write(content)
        self.log_action(f".project создан (с зависимостью на inet4.5)")

    def write_cproject_file(self, project_path):	# Создание .cproject файла
        project_name = os.path.basename(project_path)

        content = '''<?xml version="1.0" encoding="UTF-8" standalone="no"?>
<?fileVersion 4.0.0?><cproject storage_type_id="org.eclipse.cdt.core.XmlProjectDescriptionStorage">
        <storageModule moduleId="org.eclipse.cdt.core.settings">
            <cconfiguration id="org.omnetpp.cdt.gnu.config.debug.896788786">
                <storageModule buildSystemId="org.eclipse.cdt.managedbuilder.core.configurationDataProvider" id="org.omnetpp.cdt.gnu.config.debug.896788786" moduleId="org.eclipse.cdt.core.settings" name="debug">
                    <externalSettings/>
                    <extensions>
                        <extension id="org.eclipse.cdt.core.MachO64" point="org.eclipse.cdt.core.BinaryParser"/>
                        <extension id="org.eclipse.cdt.core.PE" point="org.eclipse.cdt.core.BinaryParser"/>
                        <extension id="org.eclipse.cdt.core.ELF" point="org.eclipse.cdt.core.BinaryParser"/>
                        <extension id="org.eclipse.cdt.core.GASErrorParser" point="org.eclipse.cdt.core.ErrorParser"/>
                        <extension id="org.eclipse.cdt.core.GmakeErrorParser" point="org.eclipse.cdt.core.ErrorParser"/>
                        <extension id="org.eclipse.cdt.core.GLDErrorParser" point="org.eclipse.cdt.core.ErrorParser"/>
                        <extension id="org.eclipse.cdt.core.CWDLocator" point="org.eclipse.cdt.core.ErrorParser"/>
                        <extension id="org.eclipse.cdt.core.GCCErrorParser" point="org.eclipse.cdt.core.ErrorParser"/>
                    </extensions>
                </storageModule>
                <storageModule moduleId="cdtBuildSystem" version="4.0.0">
                    <configuration artifactName="${ProjName}" buildProperties="" description="" id="org.omnetpp.cdt.gnu.config.debug.896788786" name="debug" parent="org.omnetpp.cdt.gnu.config.debug">
                        <folderInfo id="org.omnetpp.cdt.gnu.config.debug.896788786." name="/" resourcePath="">
                            <toolChain id="org.omnetpp.cdt.gnu.toolchain.debug.864014990" name="C++ Toolchain for OMNeT++" superClass="org.omnetpp.cdt.gnu.toolchain.debug">
                                <targetPlatform binaryParser="org.eclipse.cdt.core.ELF;org.eclipse.cdt.core.MachO64;org.eclipse.cdt.core.PE" id="org.omnetpp.cdt.targetPlatform.1759300059" isAbstract="false" name="Windows, Linux, Mac" osList="win32,linux,macosx" superClass="org.omnetpp.cdt.targetPlatform"/>
                                <builder id="org.omnetpp.cdt.gnu.builder.debug.250579756" keepEnvironmentInBuildfile="false" managedBuildOn="true" name="OMNeT++ Make Builder (opp_makemake)" superClass="org.omnetpp.cdt.gnu.builder.debug"/>
                                <tool id="cdt.managedbuild.tool.gnu.archiver.base.1171505662" name="GCC Archiver" superClass="cdt.managedbuild.tool.gnu.archiver.base"/>
                                <tool id="cdt.managedbuild.tool.gnu.cpp.compiler.base.392345207" name="GCC C++ Compiler" superClass="cdt.managedbuild.tool.gnu.cpp.compiler.base">
                                    <inputType id="cdt.managedbuild.tool.gnu.cpp.compiler.input.1240425070" superClass="cdt.managedbuild.tool.gnu.cpp.compiler.input"/>
                                </tool>
                                <tool id="cdt.managedbuild.tool.gnu.c.compiler.base.398950641" name="GCC C Compiler" superClass="cdt.managedbuild.tool.gnu.c.compiler.base">
                                    <inputType id="cdt.managedbuild.tool.gnu.c.compiler.input.1869017560" superClass="cdt.managedbuild.tool.gnu.c.compiler.input"/>
                                </tool>
                                <tool id="cdt.managedbuild.tool.gnu.c.linker.base.870938561" name="GCC C Linker" superClass="cdt.managedbuild.tool.gnu.c.linker.base"/>
                                <tool id="cdt.managedbuild.tool.gnu.cpp.linker.base.870143497" name="GCC C++ Linker" superClass="cdt.managedbuild.tool.gnu.cpp.linker.base">
                                    <inputType id="cdt.managedbuild.tool.gnu.cpp.linker.input.2029188730" superClass="cdt.managedbuild.tool.gnu.cpp.linker.input">
                                        <additionalInput kind="additionalinputdependency" paths="$(USER_OBJS)"/>
                                        <additionalInput kind="additionalinput" paths="$(LIBS)"/>
                                    </inputType>
                                </tool>
                                <tool id="cdt.managedbuild.tool.gnu.assembler.base.1139256130" name="GCC Assembler" superClass="cdt.managedbuild.tool.gnu.assembler.base">
                                    <inputType id="cdt.managedbuild.tool.gnu.assembler.input.1534794832" superClass="cdt.managedbuild.tool.gnu.assembler.input"/>
                                </tool>
                        </toolChain>
                    </folderInfo>
                    <sourceEntries>
                        <entry flags="VALUE_WORKSPACE_PATH" kind="sourcePath" name="simulations"/>
                    </sourceEntries>
                </configuration>
            </storageModule>
            <storageModule moduleId="org.eclipse.cdt.core.externalSettings"/>
        </cconfiguration>
        <cconfiguration id="org.omnetpp.cdt.gnu.config.release.164575026">
            <storageModule buildSystemId="org.eclipse.cdt.managedbuilder.core.configurationDataProvider" id="org.omnetpp.cdt.gnu.config.release.164575026" moduleId="org.eclipse.cdt.core.settings" name="release">
                    <externalSettings/>
                    <extensions>
                        <extension id="org.eclipse.cdt.core.MachO64" point="org.eclipse.cdt.core.BinaryParser"/>
                        <extension id="org.eclipse.cdt.core.PE" point="org.eclipse.cdt.core.BinaryParser"/>
                        <extension id="org.eclipse.cdt.core.ELF" point="org.eclipse.cdt.core.BinaryParser"/>
                        <extension id="org.eclipse.cdt.core.GASErrorParser" point="org.eclipse.cdt.core.ErrorParser"/>
                        <extension id="org.eclipse.cdt.core.GmakeErrorParser" point="org.eclipse.cdt.core.ErrorParser"/>
                        <extension id="org.eclipse.cdt.core.GLDErrorParser" point="org.eclipse.cdt.core.ErrorParser"/>
                        <extension id="org.eclipse.cdt.core.CWDLocator" point="org.eclipse.cdt.core.ErrorParser"/>
                        <extension id="org.eclipse.cdt.core.GCCErrorParser" point="org.eclipse.cdt.core.ErrorParser"/>
                    </extensions>
                </storageModule>
                <storageModule moduleId="cdtBuildSystem" version="4.0.0">
                    <configuration artifactName="${ProjName}" buildProperties="" description="" id="org.omnetpp.cdt.gnu.config.release.164575026" name="release" parent="org.omnetpp.cdt.gnu.config.release">
                        <folderInfo id="org.omnetpp.cdt.gnu.config.release.164575026." name="/" resourcePath="">
                            <toolChain id="org.omnetpp.cdt.gnu.toolchain.release.1584197496" name="C++ Toolchain for OMNeT++" superClass="org.omnetpp.cdt.gnu.toolchain.release">
                                <targetPlatform binaryParser="org.eclipse.cdt.core.ELF;org.eclipse.cdt.core.MachO64;org.eclipse.cdt.core.PE" id="org.omnetpp.cdt.targetPlatform.1218818660" isAbstract="false" name="Windows, Linux, Mac" osList="win32,linux,macosx" superClass="org.omnetpp.cdt.targetPlatform"/>
                                <builder id="org.omnetpp.cdt.gnu.builder.release.1782789084" keepEnvironmentInBuildfile="false" managedBuildOn="true" name="OMNeT++ Make Builder (opp_makemake)" superClass="org.omnetpp.cdt.gnu.builder.release"/>
                                <tool id="cdt.managedbuild.tool.gnu.archiver.base.87372963" name="GCC Archiver" superClass="cdt.managedbuild.tool.gnu.archiver.base"/>
                                <tool id="cdt.managedbuild.tool.gnu.cpp.compiler.base.1771021756" name="GCC C++ Compiler" superClass="cdt.managedbuild.tool.gnu.cpp.compiler.base">
                                    <inputType id="cdt.managedbuild.tool.gnu.cpp.compiler.input.1457057842" superClass="cdt.managedbuild.tool.gnu.cpp.compiler.input"/>
                                </tool>
                                <tool id="cdt.managedbuild.tool.gnu.c.compiler.base.1319113808" name="GCC C Compiler" superClass="cdt.managedbuild.tool.gnu.c.compiler.base">
                                    <inputType id="cdt.managedbuild.tool.gnu.c.compiler.input.977082502" superClass="cdt.managedbuild.tool.gnu.c.compiler.input"/>
                                </tool>
                                <tool id="cdt.managedbuild.tool.gnu.c.linker.base.125718981" name="GCC C Linker" superClass="cdt.managedbuild.tool.gnu.c.linker.base"/>
                                <tool id="cdt.managedbuild.tool.gnu.cpp.linker.base.1487119407" name="GCC C++ Linker" superClass="cdt.managedbuild.tool.gnu.cpp.linker.base">
                                    <inputType id="cdt.managedbuild.tool.gnu.cpp.linker.input.1973386447" superClass="cdt.managedbuild.tool.gnu.cpp.linker.input">
                                        <additionalInput kind="additionalinputdependency" paths="$(USER_OBJS)"/>
                                        <additionalInput kind="additionalinput" paths="$(LIBS)"/>
                                    </inputType>
                                </tool>
                                <tool id="cdt.managedbuild.tool.gnu.assembler.base.399798655" name="GCC Assembler" superClass="cdt.managedbuild.tool.gnu.assembler.base">
                                    <inputType id="cdt.managedbuild.tool.gnu.assembler.input.1880921182" superClass="cdt.managedbuild.tool.gnu.assembler.input"/>
                                </tool>
                            </toolChain>
                        </folderInfo>
                        <sourceEntries>
                            <entry flags="VALUE_WORKSPACE_PATH" kind="sourcePath" name="simulations"/>
                        </sourceEntries>
                    </configuration>
                </storageModule>
                <storageModule moduleId="org.eclipse.cdt.core.externalSettings"/>
            </cconfiguration>
        </storageModule>
        <storageModule moduleId="cdtBuildSystem" version="4.0.0">
            <project id="{project_name}.org.omnetpp.cdt.omnetppProjectType.1933057386" name="OMNeT++ Simulation" projectType="org.omnetpp.cdt.omnetppProjectType"/>
        </storageModule>
        <storageModule moduleId="scannerConfiguration">
            <autodiscovery enabled="true" problemReportingEnabled="true" selectedProfileId=""/>
            <scannerConfigBuildInfo instanceId="org.omnetpp.cdt.gnu.config.release.164575026">
                <autodiscovery enabled="true" problemReportingEnabled="true" selectedProfileId="org.omnetpp.cdt.OmnetppGCCPerProjectProfile"/>
            </scannerConfigBuildInfo>
            <scannerConfigBuildInfo instanceId="org.omnetpp.cdt.gnu.config.debug.896788786">
                <autodiscovery enabled="true" problemReportingEnabled="true" selectedProfileId="org.omnetpp.cdt.OmnetppGCCPerProjectProfile"/>
            </scannerConfigBuildInfo>
        </storageModule>
        <storageModule moduleId="org.eclipse.cdt.core.LanguageSettingsProviders"/>
        <storageModule moduleId="refreshScope"/>
        <storageModule moduleId="org.eclipse.cdt.make.core.buildtargets"/>
    </cproject>
    '''.replace("{project_name}", project_name)

        path = os.path.join(project_path, ".cproject")
        with open(path, "w", encoding="utf-8") as f:
            f.write(content)
        self.log_action(".cproject создан (с Debug и Release)")

    def write_settings_files(self, project_path):	# Создание .settings файла
        settings_path = os.path.join(project_path, ".settings")
        os.makedirs(settings_path, exist_ok=True)
    
        # language.settings.xml
        language_settings_path = os.path.join(settings_path, "language.settings.xml")
        with open(language_settings_path, "w", encoding="utf-8") as f:
            f.write('''<?xml version="1.0" encoding="UTF-8" standalone="no"?>
    <settings>
    </settings>
    ''')
        self.log_action("language.settings.xml создан")
    
        # org.eclipse.core.resources.prefs
        prefs_path = os.path.join(settings_path, "org.eclipse.core.resources.prefs")
        with open(prefs_path, "w", encoding="utf-8") as f:
            f.write('''eclipse.preferences.version=1
    encoding/<project>=UTF-8
    ''')
        self.log_action("org.eclipse.core.resources.prefs создан")
    
        # org.eclipse.cdt.core.prefs — задаёт Debug/Release как конфигурации CDT
        cdt_prefs_path = os.path.join(settings_path, "org.eclipse.cdt.core.prefs")
        with open(cdt_prefs_path, "w", encoding="utf-8") as f:
            f.write('''eclipse.preferences.version=1
    indexerId=org.eclipse.cdt.core.fastIndexer
    indexerPrefsVersion=2
    ''')
        self.log_action("org.eclipse.cdt.core.prefs создан")

    def export_ned(self, path):
        net_name = self.network_name_var.get().strip() or "MyNetwork"
        package_name = os.path.basename(self.chosen_path).strip() or "MyProject"
    
        radio_medium_type = "UnitDiskRadioMedium"  # Жёстко зафиксирован
    
        header = [
            f"package {package_name};",
            "",
            "import inet.networklayer.configurator.ipv4.Ipv4NetworkConfigurator;",
            "import inet.networklayer.ipv4.RoutingTableRecorder;",
            "import inet.physicallayer.wireless.unitdisk.UnitDiskRadioMedium;",
            "import inet.visualizer.contract.IIntegratedVisualizer;",
            "import inet.node.aodv.AodvRouter;",
            "import inet.node.dsdv.DsdvRouter;",
            "",
        ]
    
        submods = []
        xv = self.visualizer_settings.get("x", 470)
        yv = self.visualizer_settings.get("y", 250)
    
        # Visualizer
        submods.append(
            '        visualizer: <default(firstAvailableOrEmpty("IntegratedCanvasVisualizer"))> like IIntegratedVisualizer if typename != "" {'
        )
        submods.append('            parameters:')
        submods.append(f'                @display("p={xv},{yv}");')
        submods.append('        }')
    
        xr = self.radio_medium_settings.get("x", 100)
        yr = self.radio_medium_settings.get("y", 100)

        # RadioMedium
        submods.append(f"        radioMedium: {radio_medium_type} " + "{")
        submods.append(f'            @display("p={xr},{yr}");')
        submods.append("        }")

        # Configurator (Ipv4NetworkConfigurator)
        submods.append("        configurator: Ipv4NetworkConfigurator {")
        submods.append('            @display("p=300,100");')
        submods.append("        }")

        # RoutingTableRecorder
        submods.append("        routingTableRecorder: RoutingTableRecorder {")
        submods.append('            @display("p=400,100");')
        submods.append("        }")

        # Узлы
        for tag, (cx, cy) in self.node_centers.items():
            ned_type = 'AodvRouter'

            submods.append(f"        {tag}: {ned_type} " + "{")
            submods.append(f'            @display("p={int(cx)},{int(cy)}");')
    
            submods.append("        }")
    
        body = [
            f"network {net_name}",
            "{",
            "    parameters:",
            '        @display("bgb=800,600");',
            "",
            "    submodules:",
            *submods,
            "}"
        ]
    
        text = "\n".join(header + body)
    
        if path is None:
            from tkinter import filedialog
            path = filedialog.asksaveasfilename(
                defaultextension=".ned",
                filetypes=[("NED files", "*.ned")],
                title="Сохранить .ned"
            )
            if not path:
                return
    
        with open(path, "w", encoding="utf-8") as f:
            f.write(text)
    
        self.log_action(f".ned файл сохранён: {path}")

    def export_ini(self, path=None):
        net_name = self.network_name_var.get().strip() or "MyNetwork"
        sim_time = getattr(self, "sim_time_var", None)
        sim_unit = getattr(self, "sim_unit_var", None)
        time_limit = f"{sim_time.get()}{sim_unit.get()}" if sim_time and sim_unit else "60min"

        ini = [
            "[General]",
            f"network = {net_name}",
            f"sim-time-limit = {time_limit}",
            "",
            "# ========= Общие параметры =========",
            "seed-0-mt = 4",
            ""
        ]

        # Радиоинтерфейс
        ini.append("# ========= Радиоинтерфейс =========")
        rm = self.radio_medium_settings
        ini.extend([
            "**.wlan[*].typename = \"AckingWirelessInterface\"",
            f"**.wlan[*].bitrate = {rm.get('bitrate', '2Mbps')}",
            f"**.wlan[*].mac.headerLength = {rm.get('mac_header_length', '20B')}",
            "**.wlan[*].radio.typename = \"UnitDiskRadio\"",
            f"**.wlan[*].radio.transmitter.headerLength = {rm.get('tx_header_length', '96b')}",
            ""
        ])
        for node, radius in self.node_radius.items():
            ini.append(f"*.{node}.wlan[0].radio.transmitter.communicationRange = {radius}m")

        ini.extend([
            "",
            "**.wlan[*].radio.transmitter.interferenceRange = 0m",
            "**.wlan[*].radio.transmitter.detectionRange = 0m",
            "**.wlan[*].radio.receiver.ignoreInterference = true",
            ""
        ])

        # Мобильность
        ini.append("# ========= Мобильность =========")
        for node, base_params in self.node_mobility.items():
            mobility_params = self.node_mobility_params.get(node, {})
            mobility_type = mobility_params.get("mobility_type", "MassMobility")
    
            if base_params.get("immobile", False):
                ini.append(f"*.{node}.mobility.typename = \"StationaryMobility\"")
                ini.append("")
            else:
                ini.append(f"*.{node}.mobility.typename = \"{mobility_type}\"")
                ini.append("*.{0}.mobility.initFromDisplayString = true".format(node))
                speed = mobility_params.get("speed", base_params.get("speed", 3))
                ini.append(f"*.{node}.mobility.speed = {speed}mps")

                if "angle" in mobility_params:
                    ini.append(f"*.{node}.mobility.angle = {mobility_params['angle']}deg")
                if "angleDelta" in mobility_params:
                    ini.append(f"*.{node}.mobility.angleDelta = {mobility_params['angleDelta']}deg")
                if "updateInterval" in mobility_params:
                    ini.append(f"*.{node}.mobility.updateInterval = {mobility_params['updateInterval']}s")
                if "changeInterval" in mobility_params:
                    ini.append(f"*.{node}.mobility.changeInterval = {mobility_params['changeInterval']}")

                ini.append("")

        # Визуализация и запись
        ini.extend([
            "# ========= Визуализация =========",
            "**.networkRouteVisualizer.displayRoutes = true",
            "**.routingTableRecorder.dumpPeriod = 1s",
            "**.dataLinkVisualizer.displayLinks = true",
            "**.*.wlan[*].radio.displayCommunicationRange = true",
            "",
            "# ========= Запись данных =========",
            "**.vector-recording = true",
            "**.scalar-recording = true",
            "**.udpApp[*].vector-recording = true",
            "**.udpApp[*].scalar-recording = true",
            ""
        ])

        # Передачи
        from collections import defaultdict
        send_map = defaultdict(list)
        recv_map = defaultdict(list)

        for tr in self.traffic:
            send_map[tr["source"]].append(tr)
            recv_map[tr["target"]].append(tr)

        proto = self.routing_protocol.upper()
        ini.append(f"[Config {proto}]")
        ini.append(f"*.**.routing.typename = \"{self.routing_protocol}Router\"")

        # constraintArea
        ini.extend([
            "**.mobility.constraintAreaMinX = 0m",
            "**.mobility.constraintAreaMaxX = 1200m",
            "**.mobility.constraintAreaMinY = 0m",
            "**.mobility.constraintAreaMaxY = 600m",
            "**.mobility.constraintAreaMinZ = 0m",
            "**.mobility.constraintAreaMaxZ = 0m"
        ])

        for src, items in send_map.items():
            ini.append(f"*.{src}.numApps = {len(items)}")
            for i, tr in enumerate(items):
                dst = tr["target"]
                length = tr.get("length", 1024)
                interval = tr.get("interval", "1s")
                port = tr.get("port", 9001)
                ini.extend([
                    f"*.{src}.app[{i}].typename = \"UdpBasicApp\"",
                    f"*.{src}.app[{i}].destAddresses = \"{dst}\"",
                    f"*.{src}.app[{i}].localPort = {port}",
                    f"*.{src}.app[{i}].destPort = {port}",
                    f"*.{src}.app[{i}].messageLength = {length}",
                    f"*.{src}.app[{i}].sendInterval = {interval}",
                    f"*.{src}.app[{i}].startTime = 5s",
                    ""
                ])

        for dst, items in recv_map.items():
            ini.append(f"*.{dst}.numApps = {len(items)}")
            for i, tr in enumerate(items):
                port = tr.get("port", 9001)
                recv_type = tr.get("receiver_type", "UdpSink")
                ini.extend([
                    f"*.{dst}.app[{i}].typename = \"{recv_type}\"",
                    f"*.{dst}.app[{i}].localPort = {port}",
                    ""
                ])

        ini.append("*.visualizer.routingTableVisualizer.displayRoutingTables = true")
        ini.append("*.visualizer.networkRouteVisualizer.displayRoutes = true")
        ini.append("*.visualizer.dataLinkVisualizer.packetFilter = \"AODV*\"")

        ini.append("")
        text = "\n".join(ini)

        if path is None:
            from tkinter import filedialog
            path = filedialog.asksaveasfilename(
                defaultextension=".ini",
                filetypes=[("INI files", "*.ini")],
                title="Сохранить .ini"
            )
            if not path:
                return

        with open(path, "w", encoding="utf-8") as f:
            f.write(text)
        self.log_action(f".ini файл сохранён: {path}")

